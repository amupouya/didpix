#include <didpix/apps/inspector/files.hpp>
#include <didpix/tensor/view.hpp>
#include <algorithm>

namespace didpix::apps::inspector {

bool Inventory::complete() const {
    return std::ranges::all_of(resources, [](auto &entry) {
        auto state = entry.second.state;
        return state == FileState::verified || state == FileState::present;
    });
}

Inventory files(const Artifact &a, const model::Files &supplied, std::stop_token stop) {
    tensor::checkpoint(stop);
    Inventory result;
    auto &manifest = a.info().manifest;
    for (size_t i = 0; i < manifest.size(); ++i) {
        tensor::checkpoint(stop);
        auto &part = manifest[i];
        auto &file = result.resources[part.location];
        file.required = std::max(file.required, part.range.end());
        file.entries.push_back(i);
    }
    for (auto &[name, file] : result.resources) {
        tensor::checkpoint(stop);
        auto it = supplied.find(name);
        if (it == supplied.end()) {
            continue;
        }
        file.supplied = it->second.bytes().size();
        file.digest = it->second.digest();
        if (*file.supplied < file.required) {
            file.state = FileState::short_file;
            continue;
        }
        // The ONNX checksum covers the entire file even when several weights share it.
        const model::External *check = nullptr;
        for (auto index : file.entries) {
            auto &part = manifest[index];
            if (part.checksum.empty()) {
                continue;
            }
            if (check && check->checksum != part.checksum) {
                file.state = FileState::invalid;
                break;
            }
            check = &part;
        }
        if (file.state == FileState::invalid) {
            continue;
        }
        if (!check) {
            file.state = FileState::present;
            continue;
        }
        try {
            model::verify({check, 1}, supplied, stop);
            file.state = FileState::verified;
        } catch (const std::invalid_argument &) {
            file.state = FileState::invalid;
        }
    }
    return result;
}

} // namespace didpix::apps::inspector
