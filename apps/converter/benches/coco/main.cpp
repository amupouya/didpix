#include <didpix/apps/converter/batch.hpp>
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <unordered_map>

namespace {
namespace fs = std::filesystem;
using namespace didpix;
using namespace didpix::apps::converter;

// A new directory per run permits exclusive creation and independent readback.
class Output {
public:
    explicit Output(const fs::path &root) : root_(root) {
        if (!fs::create_directory(root_)) {
            throw std::invalid_argument("Output directory already exists");
        }
    }

    void save(const Sidecar &info, std::span<const std::byte> bytes) {
        if (!identity_.emplace(info.request.path, info).second) {
            throw std::logic_error("Duplicate label file");
        }
        std::ofstream out;
        out.exceptions(std::ios::failbit | std::ios::badbit);
        out.open(root_ / info.request.path, std::ios::binary);
        out.write(reinterpret_cast<const char *>(bytes.data()), bytes.size());
        out.close();
    }

    Artifact open(const Request &request) const {
        return {identity_.at(request.path), io::Reader(io::File(root_ / request.path))};
    }

private:
    fs::path root_;
    std::unordered_map<std::string, Sidecar> identity_;
};

Request request(uint64_t image, std::string path) {
    return {{{{5, image}, 2}, image},
            std::move(path),
            {fmt::yolo::profile(fmt::yolo::Task::detect).key,
             {10, 7},
             {2, 1},
             {3, 1},
             {4, 1},
             {5, 1},
             "edges",
             {{6, 1}}}};
}

void convert(const fs::path &input, const fs::path &destination) {
    const Source source(io::Reader(io::File(input)), {10, 7});
    const auto &catalog = source.index().catalog();
    std::vector<ann::ClassId> ids;
    for (const auto &category : catalog.categories) {
        ids.push_back(category.id);
    }
    std::ranges::sort(ids);
    Mapping mapping({3, 1}, std::move(ids));
    std::vector<Plan> plans;
    std::vector<Request> manifest;
    plans.reserve(source.size());
    manifest.reserve(source.size());
    auto make_request = [](const auto &image) {
        auto filename = fs::path(image.file).filename();
        return request(image.id, filename.replace_extension(".txt").string());
    };
    auto receive = [&](Detection preview) {
        manifest.push_back(preview.identity().request);
        plans.emplace_back(std::move(preview));
        if (!plans.back().ready()) {
            for (const auto &finding : plans.back().preview().findings()) {
                if (finding.severity() != fmt::Severity::info) {
                    std::cerr << manifest.back().image.id << " "
                              << finding.field.subject.object.value_or(ann::ObjectKey{}).id << " "
                              << finding.field.path << " " << finding.reason << '\n';
                }
            }
        }
    };
    detect_all(source, mapping, make_request, receive);
    Output output(destination);
    const auto result = run(
        plans, manifest, mapping, [&](const auto &info, auto bytes) { output.save(info, bytes); },
        [&](const auto &entry) { return output.open(entry); }, {.tolerance = 1e-8});
    if (!result.passed() || result.verified != source.size()) {
        throw std::runtime_error("Incomplete conversion or failed readback");
    }
}
} // namespace

int main(int argc, char **argv) {
    if (argc != 3) {
        return 2;
    }
    try {
        const auto start = std::chrono::steady_clock::now();
        convert(argv[1], argv[2]);
        const auto elapsed = std::chrono::steady_clock::now() - start;
        std::cout << std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count() << '\n';
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
