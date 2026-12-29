#include <didpix/media/mesh.hpp>
#include <assimp/Exporter.hpp>
#include <assimp/Importer.hpp>
#include <assimp/MemoryIOWrapper.h>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <algorithm>
#include <cmath>
#include <cstring>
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

const char *filename(Format format) {
    switch (format) {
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

void validate(const MeshPart &p, const Limits &limits) {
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
    limits.checkpoint();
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

using Images = std::map<const aiTexture *, std::shared_ptr<const Bytes>>;

Format texture_format(const Bytes &data, const Limits &limits) {
    auto kind = probe(io::Reader(data), limits);
    if (kind != Format::png && kind != Format::jpeg) {
        throw Unsupported("Expected a PNG or JPEG texture");
    }
    return kind;
}

// Copy each compressed texture once, before the importer releases its scene.
void bind_texture(MeshPart &part, const aiScene &scene, Images &images, Budget &budget) {
    if (part.diffuse.empty()) {
        return;
    }
    auto image = scene.GetEmbeddedTexture(part.diffuse.c_str());
    if (!image) {
        return;
    }
    auto &data = images[image];
    if (!data) {
        if (image->mHeight || !image->mWidth || !image->pcData) {
            throw Unsupported("Expected an encoded texture");
        }
        budget.add(1, image->mWidth);
        auto start = reinterpret_cast<const std::byte *>(image->pcData);
        data = std::make_shared<Bytes>(start, start + image->mWidth);
        texture_format(*data, budget.limit);
    }
    part.embedded = data;
    part.diffuse.clear();
}

void embed(aiScene &scene, const Bytes &image, Budget &budget) {
    budget.limit.check(image.size(), 1, UINT32_MAX);
    auto type = texture_format(image, budget.limit);
    budget.add(1, image.size());
    if (!scene.mTextures) {
        scene.mTextures = new aiTexture *[scene.mNumMeshes] {};
    }
    auto t = new aiTexture;
    scene.mTextures[scene.mNumTextures++] = t;
    // Assimp uses width in bytes and zero height for an encoded image.
    t->mWidth = static_cast<unsigned>(image.size());
    std::memcpy(t->achFormatHint, type == Format::png ? "png" : "jpg", 4);
    t->pcData = new aiTexel[1 + (image.size() - 1) / sizeof(aiTexel)]{};
    std::memcpy(static_cast<void *>(t->pcData), image.data(), image.size());
}

} // namespace

std::vector<MeshPart> read_mesh(io::Reader reader, Format format,
                                std::span<const Resource> resources, const Limits &limits) {
    auto path = filename(format);
    Input input(reader, limits);
    if (input.bytes().empty()) {
        throw Corrupt("Empty mesh");
    }
    auto io = std::make_unique<Bundle>();
    io->files.emplace(path, input.bytes());
    size_t size = input.bytes().size();
    limits.check(resources.size(), 1, limits.records);
    for (auto &file : resources) {
        size += limits.check(file.bytes.size(), 1, limits.encoded - size);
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
    if (scene->HasAnimations()) {
        throw Unsupported("Animation requires a scene profile");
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
    Budget budget{limits};
    budget.add(scene->mNumMeshes, sizeof(MeshPart));
    std::vector<MeshPart> result;
    result.reserve(scene->mNumMeshes);
    Images images;
    for (unsigned i = 0; i < scene->mNumMeshes; ++i) {
        auto &m = *scene->mMeshes[i];
        auto part = extract(m, *scene->mMaterials[m.mMaterialIndex], budget);
        bind_texture(part, *scene, images, budget);
        result.push_back(std::move(part));
    }
    return result;
}

MeshFile encode_mesh(std::span<const MeshPart> parts, Format format, const Limits &limits) {
    filename(format);
    if (parts.empty() || parts.size() > UINT32_MAX) {
        throw std::invalid_argument("Invalid part count");
    }
    if (format == Format::ply && (parts.size() != 1 || !parts.front().diffuse.empty())) {
        throw Unsupported("PLY has one untextured group");
    }
    Budget budget{limits};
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
    std::map<const Bytes *, unsigned> textures;
    for (unsigned i = 0; i < n; ++i) {
        scene.mRootNode->mMeshes[i] = i;
        scene.mMeshes[i] = new aiMesh;
        scene.mMaterials[i] = new aiMaterial;
        scene.mMeshes[i]->mMaterialIndex = i;
        populate(*scene.mMeshes[i], *scene.mMaterials[i], parts[i], budget);
        if (auto image = parts[i].embedded.get()) {
            if ((format != Format::gltf && format != Format::glb) || !parts[i].diffuse.empty()) {
                throw Unsupported("Invalid embedded texture destination");
            }
            auto [it, inserted] = textures.emplace(image, scene.mNumTextures);
            if (inserted) {
                embed(scene, *image, budget);
            }
            aiString ref("*" + std::to_string(it->second));
            scene.mMaterials[i]->AddProperty(&ref, AI_MATKEY_TEXTURE_DIFFUSE(0));
        }
    }
    Exporter exporter;
    ExportProperties props;
    props.SetPropertyString(AI_CONFIG_EXPORT_BLOB_NAME, filename(format));
    auto blob = exporter.ExportToBlob(&scene,
                                      format == Format::obj   ? "obj"
                                      : format == Format::ply ? "ply"
                                      : format == Format::glb ? "glb2"
                                                              : "gltf2",
                                      0, &props);
    if (!blob) {
        throw Unsupported(exporter.GetErrorString());
    }
    MeshFile result;
    size_t total = 0;
    for (; blob; blob = blob->next) {
        total += limits.check(blob->size, 1, limits.encoded - total);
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
