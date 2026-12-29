#include <didpix/fmt/oid.hpp>
#include <algorithm>
#include <charconv>
#include <cmath>
#include <set>

namespace didpix::fmt::oid {

namespace {

constexpr Text tables[] = {"images", "classes", "labels", "boxes", "relations", "masks", "points"};
constexpr Text fields[] = {
    "ImageID,Subset",
    "LabelName,DisplayName",
    "ImageID,LabelName,Source,Confidence",
    "ImageID,LabelName,Source,Confidence,XMin,XMax,YMin,YMax,IsOccluded,IsTruncated,IsGroupOf,"
    "IsDepiction,IsInside",
    "ImageID,LabelName1,LabelName2,RelationLabel,XMin1,XMax1,YMin1,YMax1,XMin2,XMax2,YMin2,YMax2",
    "ImageID,LabelName,MaskPath,BoxID,BoxXMin,BoxXMax,BoxYMin,BoxYMax,PredictedIoU,Clicks",
    "ImageId,Label,Source,TextLabel,X,Y,EstimatedYesNo,YesVotes,NoVotes,UnsureVotes"};

// Only fields optional in this table may be absent from the header. Preserve an unknown value
// separately from a negative flag.
bool optional(Kind kind, size_t i) {
    return (kind == Kind::images && i == 1) || (kind == Kind::points && i == 3) ||
           (kind == Kind::masks && i >= 8);
}

bool verified(Text source) {
    return source == "verification" || source == "crowdsource-verification";
}

bool unit(double n) {
    return n >= 0 && n <= 1;
}

void valid(geo::XYXY rect, size_t row) {
    if (geo::validate(rect).issue != geo::BoxIssue::none || !unit(rect.x1) || !unit(rect.y1) ||
        !unit(rect.x2) || !unit(rect.y2)) {
        throw Invalid("normalized box", row);
    }
}

} // namespace

Invalid::Invalid(std::string key, size_t row)
    : std::invalid_argument("Invalid Open Images " + key + " at row " + std::to_string(row)),
      row(row), field(std::move(key)) {}

Profile profile(Kind kind) {
    if (kind < Kind::images || kind > Kind::points) {
        throw Invalid("table");
    }
    Profile result{{"open-images", "V7", "csv", "image", std::string(tables[size_t(kind)])},
                   "normalized",
                   "x right, y down, corners in [0,1]"};
    for (auto &operation : result.operations) {
        operation = {Status::partial,
                     "Mask pixels and external resources are supplied separately.",
                     "Open Images V7, tests/oid.cpp",
                     {"source", "original columns"},
                     {}};
    }
    return result;
}

Columns::Columns(Kind k, std::span<const std::string> header) : kind_(k), size_(header.size()) {
    if (k < Kind::images || k > Kind::points) {
        throw Invalid("table");
    }
    std::set<Text> seen;
    for (auto &name : header) {
        if (name.empty() || !seen.insert(name).second) {
            throw Invalid("duplicate or empty column");
        }
    }
    Text names = fields[size_t(k)];
    for (size_t i = 0;; ++i) {
        auto end = names.find(',');
        auto key = names.substr(0, end);
        auto it = std::ranges::find(header, key);
        if (k == Kind::points && i == 0 && it == header.end()) {
            it = std::ranges::find(header, "ImageID");
        }
        if (it == header.end() && !optional(k, i)) {
            throw Invalid(std::string(key));
        }
        at_[i] = size_t(it - header.begin());
        if (end == names.npos) {
            break;
        }
        names.remove_prefix(end + 1);
    }
}

Fact Columns::parse(std::span<const std::string> row, size_t index) const {
    if (row.size() != size_) {
        throw Invalid("column count", index);
    }
    auto get = [&](size_t i) -> Text {
        auto value = at_[i] == size_ ? Text{} : Text(row[at_[i]]);
        if (value.empty() && !optional(kind_, i)) {
            throw Invalid("empty field", index);
        }
        return value;
    };
    auto number = [&]<typename T>(size_t i, T) {
        auto s = get(i);
        T v;
        if (s.empty()) {
            throw Invalid("number", index);
        }
        auto end = s.data() + s.size();
        auto r = std::from_chars(s.data(), end, v);
        if (r.ec != std::errc{} || r.ptr != end) {
            throw Invalid("number", index);
        }
        return v;
    };
    auto normalized = [&](size_t i) {
        auto v = number(i, 0.);
        if (!unit(v)) {
            throw Invalid("normalized value", index);
        }
        return v;
    };
    auto box = [&](size_t i) {
        geo::XYXY b{normalized(i), normalized(i + 2), normalized(i + 1), normalized(i + 3)};
        valid(b, index);
        return b;
    };
    auto flag = [&](size_t i) {
        int v = number(i, 0);
        if (v < -1 || v > 1) {
            throw Invalid("flag", index);
        }
        return Flag(v);
    };
    auto id = get(0), label = get(1);
    switch (kind_) {
    case Kind::images:
        return Image{id, label};
    case Kind::classes:
        return Category{id, label};
    case Kind::labels: {
        auto score = normalized(3);
        if (verified(get(2)) && score != 0 && score != 1) {
            throw Invalid("verified confidence", index);
        }
        return Label{id, label, get(2), score};
    }
    case Kind::boxes:
        if (normalized(3) != 1) {
            throw Invalid("box confidence", index);
        }
        return Box{id, label, get(2), 1, box(4), flag(8), flag(9), flag(10), flag(11), flag(12)};
    case Kind::relations: {
        auto a = box(4), b = box(8);
        if (get(3) == "is" && a != b) {
            throw Invalid("attribute boxes", index);
        }
        return Relation{id, label, get(2), get(3), a, b};
    }
    case Kind::masks: {
        (void)relative_path(get(2));
        std::optional<double> quality;
        if (!get(8).empty()) {
            quality = normalized(8);
        }
        return Mask{id, label, get(2), get(3), box(4), quality, get(9)};
    }
    case Kind::points: {
        auto answer = get(6);
        if (answer != "yes" && answer != "no" && answer != "unsure") {
            throw Invalid("point vote", index);
        }
        return Point{id,
                     label,
                     get(2),
                     get(3),
                     {normalized(4), normalized(5)},
                     answer == "yes"  ? Flag::yes
                     : answer == "no" ? Flag::no
                                      : Flag::unknown,
                     {number(7, uint64_t{}), number(8, uint64_t{}), number(9, uint64_t{})}};
    }
    }
    throw Invalid("table");
}

std::optional<ann::Coverage> coverage(Label label, const Ids &ids, const Scope &images,
                                      const Scope &classes) {
    if (images.kind != Entity::sample || classes.kind != Entity::category ||
        classes.dataset != images.dataset) {
        throw Invalid("identity scope");
    }
    if (!verified(label.source)) {
        return {};
    }
    if (label.confidence != 0 && label.confidence != 1) {
        throw Invalid("verified confidence");
    }
    auto image = ids.find(images, std::string(label.image)),
         category = ids.find(classes, std::string(label.label));
    if (!image || !category) {
        throw Invalid("unresolved identity");
    }
    return ann::Coverage{{image->local, {category->local}},
                         label.confidence == 0 ? ann::Examination::negative
                                               : ann::Examination::partial,
                         ann::LabelFile::present};
}

geo::XYXY pixels(const Box &box, geo::Size2 size) {
    valid(box.rect, 0);
    return geo::denormalize(box.rect, size);
}

} // namespace didpix::fmt::oid
