#include <didpix/media/mesh.hpp>
#include <assimp/Exporter.hpp>
#include <assimp/Importer.hpp>
#include <assimp/MemoryIOWrapper.h>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <algorithm>
#include <cmath>
#include <limits>
#include <map>

namespace didpix::media {
namespace {
using namespace Assimp;
/// Restrict both the main document and auxiliary reads to the explicit bundle.
class Bundle final : public IOSystem {
public:
    std::map<std::string_view, std::span<const std::byte>, std::less<>> files;
    bool Exists(const char *path) const override { return files.contains(path); }
    char getOsSeparator() const override { return '/'; }
    IOStream *Open(const char *path, const char *mode) override {
        auto it = files.find(path);
        if (it == files.end() || *mode != 'r') {
            return nullptr;
        }
        return new MemoryIOStream(reinterpret_cast<const uint8_t *>(it->second.data()),
                                  it->second.size());
    }
    void Close(IOStream *file) override { delete file; }
};

const char *filename(Format f) {
    switch (f) {
    case Format::obj:
        return "asset.obj";
    case Format::ply:
        return "asset.ply";
    case Format::gltf:
        return "asset.gltf";
    case Format::glb:
        return "asset.glb";
    default:
        throw Unsupported("Expected OBJ, PLY or glTF");
    }
}

struct Budget {
    const Limits &limit;
    size_t count = 0, bytes = 0;
    void add(size_t n, size_t width) {
        count += limit.check(n, 1, limit.records - count);
        bytes += limit.check(n, width, limit.decoded - bytes);
    }
};

float narrow(double x) {
    if (!std::isfinite(x) || std::abs(x) > std::numeric_limits<float>::max()) {
        throw std::invalid_argument("Mesh coordinate outside float range");
    }
    return static_cast<float>(x);
}
void validate(const MeshPart &p, const Limits &l) {
    const auto n = p.vertices.size();
    if (!n || p.faces.empty() || n > UINT32_MAX || p.faces.size() > UINT32_MAX) {
        throw std::invalid_argument("Invalid mesh size");
    }
    for (auto m : {p.normals.size(), p.uv.size(), p.colors.size()}) {
        if (m && m != n) {
            throw std::invalid_argument("Vertex attribute count");
        }
    }
    for (const auto *s : {&p.name, &p.material, &p.diffuse}) {
        if (s->size() >= sizeof(aiString{}.data) || s->find_first_of("\r\n") != std::string::npos ||
            s->find('\0') != std::string::npos) {
            throw std::invalid_argument("Invalid asset name");
        }
    }
    l.checkpoint();
}
MeshPart extract(const aiMesh &m, const aiMaterial &mat, Budget &budget) {
    MeshPart p;
    p.name = m.mName.C_Str();
    p.material = mat.GetName().C_Str();
    aiString texture;
    if (mat.GetTexture(aiTextureType_DIFFUSE, 0, &texture) == AI_SUCCESS) {
        p.diffuse = texture.C_Str();
    }
    if (m.HasBones() || m.mNumAnimMeshes || m.GetNumUVChannels() > 1 ||
        m.GetNumColorChannels() > 1) {
        throw Unsupported("Animated or multi-set mesh attributes");
    }
    const size_t n = m.mNumVertices;
    budget.add(n, sizeof(geo::Point3) + (m.HasNormals() ? sizeof(geo::Vec3) : 0) +
                      (m.HasTextureCoords(0) ? sizeof(geo::Point2) : 0) +
                      (m.HasVertexColors(0) ? sizeof(std::array<float, 4>) : 0));
    budget.add(m.mNumFaces, sizeof(geo::Face));
    p.vertices.resize(n);
    p.faces.resize(m.mNumFaces);
    if (m.HasNormals()) {
        p.normals.resize(n);
    }
    if (m.HasTextureCoords(0)) {
        p.uv.resize(n);
    }
    if (m.HasVertexColors(0)) {
        p.colors.resize(n);
    }
    for (size_t i = 0; i < n; ++i) {
        if (!(i % 4096)) {
            budget.limit.checkpoint();
        }
        auto v = m.mVertices[i];
        p.vertices[i] = {narrow(v.x), narrow(v.y), narrow(v.z)};
        if (!p.normals.empty()) {
            auto a = m.mNormals[i];
            p.normals[i] = {narrow(a.x), narrow(a.y), narrow(a.z)};
        }
        if (!p.uv.empty()) {
            auto a = m.mTextureCoords[0][i];
            p.uv[i] = {narrow(a.x), narrow(a.y)};
        }
        if (!p.colors.empty()) {
            auto c = m.mColors[0][i];
            p.colors[i] = {narrow(c.r), narrow(c.g), narrow(c.b), narrow(c.a)};
        }
    }
    for (size_t i = 0; i < m.mNumFaces; ++i) {
        auto &f = m.mFaces[i];
        if (f.mNumIndices != 3) {
            throw Unsupported("Expected triangle faces");
        }
        std::copy_n(f.mIndices, 3, p.faces[i].begin());
        for (auto j : p.faces[i]) {
            if (j >= n) {
                throw Corrupt("Invalid vertex index");
            }
        }
    }
    validate(p, budget.limit);
    return p;
}

void populate(aiMesh &m, aiMaterial &mat, const MeshPart &p, Budget &budget) {
    validate(p, budget.limit);
    budget.add(p.vertices.size(), sizeof(geo::Point3) +
                                      (p.normals.empty() ? 0 : sizeof(geo::Vec3)) +
                                      (p.uv.empty() ? 0 : sizeof(geo::Point2)) +
                                      (p.colors.empty() ? 0 : sizeof(std::array<float, 4>)));
    budget.add(p.faces.size(), sizeof(geo::Face));
    aiString name(p.material), texture(p.diffuse);
    if (!p.material.empty()) {
        mat.AddProperty(&name, AI_MATKEY_NAME);
    }
    if (!p.diffuse.empty()) {
        mat.AddProperty(&texture, AI_MATKEY_TEXTURE_DIFFUSE(0));
    }
    m.mName = aiString(p.name);
    m.mPrimitiveTypes = aiPrimitiveType_TRIANGLE;
    m.mNumVertices = static_cast<unsigned>(p.vertices.size());
    m.mVertices = new aiVector3D[m.mNumVertices];
    if (!p.normals.empty()) {
        m.mNormals = new aiVector3D[m.mNumVertices];
    }
    if (!p.uv.empty()) {
        m.mTextureCoords[0] = new aiVector3D[m.mNumVertices];
        m.mNumUVComponents[0] = 2;
    }
    if (!p.colors.empty()) {
        m.mColors[0] = new aiColor4D[m.mNumVertices];
    }
    for (size_t i = 0; i < m.mNumVertices; ++i) {
        if (!(i % 4096)) {
            budget.limit.checkpoint();
        }
        auto v = p.vertices[i];
        m.mVertices[i] = {narrow(v.x), narrow(v.y), narrow(v.z)};
        if (m.mNormals) {
            auto a = p.normals[i];
            m.mNormals[i] = {narrow(a.x), narrow(a.y), narrow(a.z)};
        }
        if (m.mTextureCoords[0]) {
            auto a = p.uv[i];
            m.mTextureCoords[0][i] = {narrow(a.x), narrow(a.y), 0};
        }
        if (m.mColors[0]) {
            auto c = p.colors[i];
            m.mColors[0][i] = {narrow(c[0]), narrow(c[1]), narrow(c[2]), narrow(c[3])};
        }
    }
    m.mNumFaces = static_cast<unsigned>(p.faces.size());
    m.mFaces = new aiFace[m.mNumFaces];
    for (size_t i = 0; i < m.mNumFaces; ++i) {
        auto &f = m.mFaces[i];
        f.mNumIndices = 3;
        f.mIndices = new unsigned[3];
        for (size_t j = 0; j < 3; ++j) {
            if (p.faces[i][j] >= m.mNumVertices) {
                throw std::invalid_argument("Invalid vertex index");
            }
            f.mIndices[j] = static_cast<unsigned>(p.faces[i][j]);
        }
    }
}
} // namespace

std::vector<MeshPart> read_mesh(io::Reader r, Format f, std::span<const Resource> resources,
                                const Limits &l) {
    auto path = filename(f);
    Input input(r, l);
    if (input.bytes().empty()) {
        throw Corrupt("Empty mesh");
    }
    auto io = std::make_unique<Bundle>();
    io->files.emplace(path, input.bytes());
    size_t size = input.bytes().size();
    l.check(resources.size(), 1, l.records);
    for (auto &file : resources) {
        size += l.check(file.bytes.size(), 1, l.encoded - size);
        if (file.name.empty() || !io->files.emplace(file.name, file.bytes).second) {
            throw std::invalid_argument("Invalid mesh resource");
        }
    }
    Importer importer;
    importer.SetIOHandler(io.release());
    importer.SetPropertyBool(AI_CONFIG_PP_PTV_KEEP_HIERARCHY, true);
    auto scene = importer.ReadFile(path, aiProcess_ValidateDataStructure);
    if (!scene || !scene->HasMeshes()) {
        throw Corrupt(importer.GetErrorString());
    }
    if (scene->HasAnimations() || scene->HasTextures()) {
        throw Unsupported("Animation or embedded textures require a scene profile");
    }
    for (unsigned i = 0; i < scene->mNumMeshes; ++i) {
        if (scene->mMeshes[i]->HasBones()) {
            throw Unsupported("Skinned geometry");
        }
    }
    scene = importer.ApplyPostProcessing(aiProcess_PreTransformVertices);
    if (!scene) {
        throw Corrupt(importer.GetErrorString());
    }
    Budget budget{l};
    budget.add(scene->mNumMeshes, sizeof(MeshPart));
    std::vector<MeshPart> result;
    result.reserve(scene->mNumMeshes);
    for (unsigned i = 0; i < scene->mNumMeshes; ++i) {
        auto &m = *scene->mMeshes[i];
        result.push_back(extract(m, *scene->mMaterials[m.mMaterialIndex], budget));
    }
    return result;
}

MeshFile encode_mesh(std::span<const MeshPart> parts, Format f, const Limits &l) {
    filename(f);
    if (parts.empty() || parts.size() > UINT32_MAX) {
        throw std::invalid_argument("Invalid part count");
    }
    if (f == Format::ply && (parts.size() != 1 || !parts.front().diffuse.empty())) {
        throw Unsupported("PLY has one untextured group");
    }
    Budget budget{l};
    budget.add(parts.size(), sizeof(MeshPart));
    aiScene scene;
    auto n = static_cast<unsigned>(parts.size());
    scene.mRootNode = new aiNode("root");
    scene.mRootNode->mMeshes = new unsigned[n];
    scene.mRootNode->mNumMeshes = n;
    scene.mMeshes = new aiMesh *[n] {};
    scene.mNumMeshes = n;
    scene.mMaterials = new aiMaterial *[n] {};
    scene.mNumMaterials = n;
    for (unsigned i = 0; i < n; ++i) {
        scene.mRootNode->mMeshes[i] = i;
        scene.mMeshes[i] = new aiMesh;
        scene.mMaterials[i] = new aiMaterial;
        scene.mMeshes[i]->mMaterialIndex = i;
        populate(*scene.mMeshes[i], *scene.mMaterials[i], parts[i], budget);
    }
    Exporter exporter;
    ExportProperties props;
    props.SetPropertyString(AI_CONFIG_EXPORT_BLOB_NAME, filename(f));
    auto blob = exporter.ExportToBlob(&scene,
                                      f == Format::obj   ? "obj"
                                      : f == Format::ply ? "ply"
                                      : f == Format::glb ? "glb2"
                                                         : "gltf2",
                                      0, &props);
    if (!blob) {
        throw Unsupported(exporter.GetErrorString());
    }
    MeshFile result;
    size_t total = 0;
    for (; blob; blob = blob->next) {
        total += l.check(blob->size, 1, l.encoded - total);
        const auto *begin = static_cast<const std::byte *>(blob->data);
        Bytes bytes(begin, begin + blob->size);
        if (!result.primary.empty()) {
            result.resources.push_back({blob->name.C_Str(), std::move(bytes)});
        } else {
            result.primary = std::move(bytes);
        }
    }
    if (result.primary.empty()) {
        throw Corrupt("Missing mesh document");
    }
    return result;
}
} // namespace didpix::media
