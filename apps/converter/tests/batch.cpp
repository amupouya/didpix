#include <didpix/apps/converter/batch.hpp>
#include <gtest/gtest.h>
#include "fixture.hpp"
#include <map>

namespace didpix::apps::converter {

namespace {
struct Temp {
    struct File {
        Sidecar sidecar;
        std::string bytes;
    };

    std::map<std::string, File> files;
    Store save = [this](const Sidecar &info, auto bytes) {
        auto &file = files[info.request.path];
        file.sidecar = info;
        if (!bytes.empty()) {
            file.bytes.assign(reinterpret_cast<const char *>(bytes.data()), bytes.size());
        }
    };
    Reopen open = [this](const Request &r) {
        auto &file = files.at(r.path);
        return Artifact{file.sidecar, io::Reader(std::as_bytes(std::span(file.bytes)))};
    };
};
} // namespace

TEST(ConverterBatch, VerifyTheWholeSelectionWithApprovedMaskAndNegative) {
    auto source = test::source();
    auto mapping = test::mapping();
    Request manifest[] = {test::request(14), test::request(13), test::request(15)};
    auto preview = detect(source, mapping, manifest[1]);
    Approval approval{manifest[1], {preview.findings()[0], preview.findings()[1]}};
    Plan plans[] = {Plan(detect(source, mapping, manifest[0])), Plan(std::move(preview), approval),
                    Plan(detect(source, mapping, manifest[2]))};
    Temp temp;
    auto result = run(plans, manifest, mapping, temp.save, temp.open, {.examples = 0});
    EXPECT_TRUE(result.passed());
    EXPECT_EQ(result.verified, 3u);
    EXPECT_EQ(result.losses.totals.decisions, 2u);
    EXPECT_EQ(result.losses.totals.objects, 2u);
    EXPECT_TRUE(result.losses.examples.empty());
    EXPECT_EQ(temp.files.at("14.txt").bytes, "1 0.5 0.5 0.2 0.5\n");
    EXPECT_EQ(temp.files.at("13.txt").bytes, "1 0.5 0.5 0.5 0.5\n");
    EXPECT_EQ(temp.files.at("15.txt").bytes, "");
    EXPECT_EQ(result.bytes, 36u);
}

TEST(ConverterBatch, LateBlockerAndPartialManifestPreventAllStaging) {
    Request manifest[] = {test::request(14), test::request()};
    Plan plans[] = {Plan(test::prepare(14)), Plan(test::prepare())};
    Temp temp;
    EXPECT_THROW((void)run(plans, manifest, test::mapping(), temp.save, temp.open),
                 std::logic_error);
    EXPECT_THROW(
        (void)run(plans, std::span(manifest).first(1), test::mapping(), temp.save, temp.open),
        std::invalid_argument);
    plans[1] = Plan(test::prepare(15));
    manifest[1] = test::request(15);
    ++manifest[1].key.prepared.revision;
    EXPECT_THROW((void)run(plans, manifest, test::mapping(), temp.save, temp.open),
                 std::invalid_argument);
    EXPECT_TRUE(temp.files.empty());
}

TEST(ConverterBatch, AliasedOutputNamesFailBeforeWriting) {
    Request manifest[] = {test::request(14), test::request(15)};
    manifest[0].path = "A.txt";
    manifest[1].path = "a.txt";
    auto map = test::mapping();
    auto source = test::source();
    Plan plans[] = {Plan(detect(source, map, manifest[0])), Plan(detect(source, map, manifest[1]))};
    Temp temp;
    EXPECT_THROW(
        (void)run(plans, manifest, map, temp.save, temp.open, {.paths = fmt::PathCase::ascii_fold}),
        std::invalid_argument);
    EXPECT_TRUE(temp.files.empty());
}

TEST(ConverterBatch, CorruptionAndStorageFailureCannotReturnSuccess) {
    Request manifest[] = {test::request(15), test::request(14)};
    Plan plans[] = {Plan(test::prepare(15)), Plan(test::prepare(14))};
    Temp temp;
    auto corrupt = [&](const Request &r) {
        temp.files.at("14.txt").bytes = "0 0.5 0.5 0.2 0.5";
        return temp.open(r);
    };
    auto result = run(plans, manifest, test::mapping(), temp.save, corrupt);
    EXPECT_FALSE(result.passed());
    EXPECT_EQ(result.failed, 1u);
    EXPECT_EQ(result.verified, 1u);
    ASSERT_TRUE(result.error);
    EXPECT_EQ(result.error->classes, 1u);
    EXPECT_THROW((void)run(plans, manifest, test::mapping(), temp.save, temp.open, {.bytes = 17}),
                 std::length_error);
    auto fail = [](const Request &) -> Artifact { throw std::runtime_error("missing output"); };
    EXPECT_THROW((void)run(plans, manifest, test::mapping(), temp.save, fail), std::runtime_error);
}

TEST(ConverterBatch, CountAllPendingChangesBeforeAskingForApproval) {
    Request manifest[] = {test::request(13), test::request(14)};
    auto mapping = Mapping({3, 1}, {11});
    auto source = test::source();
    Plan plans[] = {Plan(detect(source, mapping, manifest[0])),
                    Plan(detect(source, mapping, manifest[1]))};
    auto review = preflight(plans, manifest, mapping, {.examples = 0});
    EXPECT_FALSE(review.ready());
    EXPECT_EQ(review.blocked, 2u);
    EXPECT_EQ(review.first_blocked, 0u);
    EXPECT_EQ(review.losses.totals.decisions, 2u);
    EXPECT_EQ(review.losses.totals.objects, 2u);
    EXPECT_TRUE(review.losses.examples.empty());
}

TEST(ConverterBatch, PreserveRowIdentityAcrossMultipleDecodeAndVerificationBlocks) {
    std::string input = R"({"images":[{"id":13,"file_name":"a.png","width":4,"height":4}],
        "categories":[{"id":91,"name":"part"}],"annotations":[)";
    std::string expected;
    for (size_t i = 0; i < 1025; ++i) {
        if (i) {
            input += ',';
        }
        input += R"({"id":)" + std::to_string(5000 - i) +
                 R"(,"image_id":13,"category_id":91,"bbox":[1,1,2,2]})";
        expected += "1 0.5 0.5 0.5 0.5\n";
    }
    input += "]}";
    auto map = test::mapping();
    auto request = test::request();
    Plan plan(detect(test::source(input), map, request));
    Temp temp;
    auto result = run({&plan, 1}, {&request, 1}, map, temp.save, temp.open);
    ASSERT_TRUE(result.passed());
    auto &file = temp.files.at(request.path);
    EXPECT_EQ(file.bytes, expected);
    EXPECT_EQ(file.sidecar.rows.at(512).object.id, 4488u);
    EXPECT_EQ(file.sidecar.rows.back().object.id, 3976u);
    file.bytes[512 * 18] = '0';
    auto changed = verify(plan, map, temp.open(request));
    ASSERT_EQ(changed.examples.size(), 1u);
    EXPECT_EQ(changed.examples[0].id, 4488u);
}
} // namespace didpix::apps::converter
