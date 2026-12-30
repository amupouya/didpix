#include <didpix/media/array.hpp>
#include <gtest/gtest.h>
#include <cstring>

namespace didpix::media {

TEST(Array, ExplicitBigEndianAndFortranOrder) {
    std::array<uint8_t, 8> b{0, 1, 0, 2, 0, 3, 0, 4};
    auto t = raw(io::Reader(std::as_bytes(std::span(b))),
                 {tensor::DType::u16, {2, 2}, tensor::Order::column, std::endian::big});
    uint16_t v = 0;
    std::memcpy(&v, t.read().at(std::array<size_t, 2>{0, 1}).data(), 2);
    EXPECT_EQ(v, 3u);
    auto file = encode_npy(t.read());
    auto info = inspect_npy(io::Reader(file));
    EXPECT_EQ(info.order, tensor::Order::column);
    EXPECT_EQ(info.offset % 64, 0u);
    EXPECT_EQ(file.size(), info.offset + 8);
    file.pop_back();
    EXPECT_THROW((void)npy(io::Reader(file)), Corrupt);
}

TEST(Array, LiteralScalarAndForbiddenObjects) {
    std::string s = "{'descr': '|u1', 'shape': (), 'fortran_order': False, }";
    s.resize(117, ' ');
    s += "\n";
    std::string file("\x93NUMPY\1\0\x76\0", 10);
    file += s;
    file += 'M';
    auto input = io::Reader(std::as_bytes(std::span(file)));
    auto t = npy(input);
    EXPECT_EQ(t.read().flat()[0], std::byte{77});
    file[22] = 'O';
    EXPECT_THROW((void)npy(input), Unsupported);
}

TEST(Array, SelectOneMemberAndCheckBudget) {
    tensor::Tensor t(tensor::DType::u8, {3}, 3);
    t.write().flat()[2] = std::byte{42};
    NamedArray entries[]{{"red", t.read()}, {"blue", t.read()}};
    auto file = encode_npz(entries);
    EXPECT_EQ(members(io::Reader(file)).size(), 2u);
    auto all = read_npz(io::Reader(file), {.decoded = 6});
    EXPECT_EQ(all.at("red").read().flat()[2], std::byte{42});
    EXPECT_THROW((void)read_npz(io::Reader(file), {.decoded = 5}), std::length_error);
    auto out = npz(io::Reader(file), "blue");
    EXPECT_EQ(out.read().flat()[2], std::byte{42});
    EXPECT_THROW((void)npz(io::Reader(file), "x"), std::out_of_range);
    EXPECT_THROW((void)npz(io::Reader(file), "red", {.decoded = 2}), std::length_error);
}

TEST(Array, MetadataKeepsExactIds) {
    std::array<uint64_t, 2> ids{UINT64_MAX, 1};
    std::array values{field("ids", ids)};
    auto b = encode_npz(values);
    auto loaded = read_npz(io::Reader(b));
    EXPECT_EQ((field<uint64_t, 2>(loaded, "ids")), ids);
    EXPECT_THROW((void)(field<double, 2>(loaded, "ids")), Corrupt);
}

TEST(Array, OffsetReaderAndIndependentHeaderAndPayloadLimits) {
    std::string header = "{'descr': '|u1', 'shape': (2,), 'fortran_order': False, }";
    header.resize(117, ' ');
    header += '\n';
    std::string file = "prefix";
    file += std::string("\x93NUMPY\1\0\x76\0", 10) + header + "AZ";
    const auto source = std::as_bytes(std::span(file));
    io::Reader reader(source);
    reader.seek(6);
    auto info = inspect_npy(reader);
    EXPECT_EQ(info.offset, 128u);
    EXPECT_EQ(reader.tell(), 6u);
    auto value = npy(reader, {.encoded = 2, .decoded = 2, .header = 118});
    EXPECT_EQ(value.read().flat()[1], std::byte{90});
    EXPECT_EQ(reader.tell(), 6u);
    EXPECT_THROW((void)npy(reader, {.header = 117}), std::length_error);
    EXPECT_THROW((void)npy(reader, {.encoded = 1}), std::length_error);
    EXPECT_THROW((void)npy(reader, {.decoded = 1}), std::length_error);
    EXPECT_THROW((void)npy(io::Reader(source.subspan(6, 23))), std::out_of_range);
    EXPECT_THROW((void)raw(reader, {info.type, info.shape, info.order, info.endian, 127}), Corrupt);
}

TEST(Array, CompressedPayloadCrossesChunksAndPreservesShapeAndBudget) {
    constexpr size_t n = 3 * 65536 + 17;
    tensor::Tensor input(tensor::DType::u8, {n}, n);
    auto bytes = input.write().flat();
    for (size_t i = 0; i < n; ++i) {
        bytes[i] = std::byte(i % 251);
    }
    NamedArray entries[]{{"first", input.read()}, {"second", input.read()}};
    auto file = encode_npz(entries);
    auto result = npz(io::Reader(file), "first", {.decoded = n});
    auto data = result.read().flat();
    ASSERT_EQ(data.size(), n);
    for (size_t i = 0; i < n; ++i) {
        ASSERT_EQ(data[i], std::byte(i % 251));
    }
    EXPECT_THROW((void)npz(io::Reader(file), "first", {.decoded = n - 1}), std::length_error);
    EXPECT_THROW((void)npz(io::Reader(file), "first", {.header = 10}), std::length_error);
    EXPECT_THROW((void)npz(io::Reader(file), "first", {.records = 1}), std::length_error);
}

TEST(Array, CompressedBooleanValidationAndDeferredChecksum) {
    tensor::Tensor input(tensor::DType::boolean, {2}, 2);
    input.write().flat()[1] = std::byte{2};
    NamedArray entries[]{{"bools", input.read()}};
    auto bad = encode_npz(entries);
    EXPECT_THROW((void)npz(io::Reader(bad), "bools"), Corrupt);
    input.write().flat()[1] = std::byte{1};
    auto file = encode_npz(entries);
    auto ok = npz(io::Reader(file), "bools");
    ASSERT_EQ(ok.read().flat()[1], std::byte{1});
    // One entry, no comment. Alter the CRC in both ZIP headers.
    constexpr size_t central = 46 + sizeof("bools.npy") - 1 + 22;
    ASSERT_GT(file.size(), central + 14);
    file[14] ^= std::byte{1};
    file[file.size() - central + 16] ^= std::byte{1};
    EXPECT_THROW((void)npz(io::Reader(file), "bools"), Corrupt);
}

} // namespace didpix::media
