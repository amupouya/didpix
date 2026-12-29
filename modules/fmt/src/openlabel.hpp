#pragma once

#include <didpix/fmt/openlabel.hpp>
#include "json.hpp"
#include <map>
#include <set>

namespace didpix::fmt::openlabel::detail {

using J = json::Value;

inline void limit(bool failed) {
    if (failed) {
        throw std::length_error("OpenLABEL resource limit");
    }
}

inline void poll(const Limits &limits) {
    if (limits.stop.stop_requested()) {
        throw std::system_error(std::make_error_code(std::errc::operation_canceled));
    }
}

inline json::Limits budget(const Limits &limits) {
    return {limits.bytes, limits.depth, limits.values, limits.field, limits.stop};
}

inline const J *member(const J &v, const char *name) {
    if (!v.IsObject()) {
        throw Invalid(name);
    }
    auto it = v.FindMember(name);
    return it == v.MemberEnd() ? nullptr : &it->value;
}

inline const J &get(const J &v, const char *name) {
    auto p = member(v, name);
    if (!p) {
        throw Invalid(name);
    }
    return *p;
}

inline std::string text(const J &v, const char *name, bool required = false) {
    auto p = member(v, name);
    if (p && p->IsString()) {
        return std::string(json::text(*p));
    }
    if (required || p) {
        throw Invalid(name);
    }
    return {};
}

template <class F>
void fields(const J *map, F visit) {
    if (!map) {
        return;
    }
    if (!map->IsObject()) {
        throw Invalid("object");
    }
    for (auto &item : map->GetObject()) {
        visit(std::string(json::text(item.name)), item.value);
    }
}

std::vector<Named> named(const J *object);
void validate_schema(const J &root);
void coordinates(const J &root, struct Index &index, const Limits &limits);
void transforms(const J &props, Id frame, Index &index, const Limits &limits);
void elements(const J &root, Index &index, const Limits &limits);
geo::Rotation euler(geo::Vec3 angles, Text sequence = "ZYX");
geo::Rotation quaternion(double x, double y, double z, double w);

// Keep the validated source bytes alongside derived evidence. An edited document receives a new
// index.
struct Index {
    std::string bytes;
    Evidence evidence;
    std::map<Ref, size_t> refs;
    std::map<std::string, size_t, std::less<>> spaces;
    std::map<std::optional<Id>, std::vector<size_t>> poses;
    size_t count = 0;

    void item(const Limits &limits) {
        poll(limits);
        limit(count++ >= limits.items);
    }
};

} // namespace didpix::fmt::openlabel::detail
