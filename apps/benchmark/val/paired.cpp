/// @file Compare synchronous calls on the same host buffers with a direct ORT client.
#include <didpix/apps/benchmark/model.hpp>
#include <onnxruntime_cxx_api.h>
#include <iostream>
#include <fstream>
#include <chrono>
#include <cmath>
#include <algorithm>
using namespace didpix;
namespace b = apps::benchmark;

uint64_t clock_ns() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
}

namespace {
void prepare(std::span<const uint8_t> u, std::span<float> x, int side, int n, bool det) {
    int stride = 3 * side * side;
    for (int k = 0; k < n; k++) {
        for (int j = 0; j < side * side; j++) {
            for (int c = 0; c < 3; c++) {
                const float mean[] = {.485, .456, .406}, sd[] = {.229, .224, .225};
                float v = u[k * stride + j * 3 + c];
                x[k * stride + c * side * side + j] = det ? v : (v / 255 - mean[c]) / sd[c];
            }
        }
    }
}

void configure(Ort::SessionOptions &opt, bool gpu, bool hybrid) {
    opt.SetIntraOpNumThreads(1);
    opt.SetInterOpNumThreads(1);
    opt.SetGraphOptimizationLevel(ORT_ENABLE_ALL);
    if (gpu) {
        OrtCUDAProviderOptions p{};
        p.device_id = 0;
        p.gpu_mem_limit = 1u << 30;
        p.arena_extend_strategy = 1;
        p.cudnn_conv_algo_search = OrtCudnnConvAlgoSearchHeuristic;
        p.do_copy_in_default_stream = 1;
        opt.AppendExecutionProvider_CUDA(p);
        if (!hybrid) {
            opt.AddConfigEntry("session.disable_cpu_ep_fallback", "1");
        }
    }
}

bool measure(model::Session &session, Ort::Session &direct, Ort::MemoryInfo &mem, bool det, int i,
             int n, int batch, std::vector<float> &x, std::vector<b::Sample> &rows) {
    const char *name = det ? "images" : "input", *out = "output";
    const int side = det ? 416 : 224, stride = 3 * side * side;
    b::Now now = clock_ns;
    std::vector<int64_t> shape{n, 3, side, side},
        dest = det ? std::vector<int64_t>{1, 3549, 85} : std::vector<int64_t>{n, 1000};
    std::vector<float> a(det ? 3549 * 85 : n * 1000), z(a.size());
    auto inp = Ort::Value::CreateTensor<float>(mem, x.data(), n * stride, shape.data(), 4);
    auto res = Ort::Value::CreateTensor<float>(mem, z.data(), z.size(), dest.data(), dest.size());
    auto dtype = tensor::DType::f32;
    model::Input feed{name,
                      {std::as_bytes(std::span(x).first(n * stride)), dtype,
                       tensor::Layout(tensor::Shape(shape.begin(), shape.end()))}};
    model::Output target{out,
                         {},
                         tensor::Writable{std::as_writable_bytes(std::span(a)), dtype,
                                          tensor::Layout(tensor::Shape(dest.begin(), dest.end()))}};
    b::Trace trace;
    std::vector<b::Receipt> receipts;
    auto didpix_call = [&]() {
        auto start = now();
        (void)b::dispatch(session,
                          {std::span(rows).first(n),
                           size_t(i),
                           b::Phase::steady,
                           {},
                           now,
                           start,
                           trace,
                           receipts},
                          {{&feed, 1}, {&target, 1}});
        return now() - start;
    };
    auto direct_call = [&]() {
        Ort::RunOptions options;
        auto start = now();
        direct.Run(options, &name, &inp, 1, &out, &res, 1);
        return now() - start;
    };
    // Prime each independent session four times. Reverse call order on alternating batches.
    if (!i) {
        for (int w = 0; w < 4; w++) {
            didpix_call();
            trace = {};
            direct_call();
        }
    }
    uint64_t t, v;
    if ((i / batch) % 2) {
        v = direct_call();
        t = didpix_call();
    } else {
        t = didpix_call();
        v = direct_call();
    }
    // Raw output validation deliberately occurs outside both timed intervals.
    size_t mismatch = 0;
    for (size_t j = 0; j < a.size(); j++) {
        if (a[j] != z[j] || !std::isfinite(a[j])) {
            ++mismatch;
        }
    }

    std::cout << i << " " << n << " " << t << " " << v << " " << mismatch << " " << a.size()
              << "\n";
    return mismatch == 0;
}
} // namespace
int main(int argc, char **argv) try {
    if (argc != 4) {
        throw std::invalid_argument("Expected classify|detect cpu|gpu|hybrid count");
    }
    const std::string task = argv[1], provider = argv[2];
    if ((task != "classify" && task != "detect") ||
        (provider != "cpu" && provider != "gpu" && provider != "hybrid")) {
        throw std::invalid_argument("Unknown task or provider");
    }

    const bool det = std::string(argv[1]) == "detect", gpu = std::string(argv[2]) != "cpu";
    const int total = std::stoi(argv[3]), side = det ? 416 : 224, stride = 3 * side * side,
              batch = det ? 1 : 8;
    if (total <= 0 || total > (det ? 5000 : 3925)) {
        throw std::invalid_argument("Invalid sample limit");
    }
    const char *path = det ? "tiny.onnx" : "mobile.onnx";
    const char *out = "output";
    auto backend =
        gpu ? model::onnx_cuda({.allow_cpu = std::string(argv[2]) == "hybrid"}) : model::onnx_cpu();
    if (!backend) {
        throw std::runtime_error("Requested runtime unavailable");
    }
    model::Artifact file{io::Reader{io::File{path}}};
    model::Session session(backend.value(), model::Graph(file), file, {{out, "raw"}});
    Ort::Env env(ORT_LOGGING_LEVEL_ERROR, "client");
    Ort::SessionOptions opt;
    configure(opt, gpu, provider == "hybrid");
    const std::filesystem::path model_path(path);
    Ort::Session direct(env, model_path.c_str(), opt);
    auto mem = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
    std::ifstream input(det ? "coco.bgr" : "val.rgb", std::ios::binary);
    std::vector<uint8_t> u(batch * stride);
    std::vector<float> x(batch * stride);

    std::vector<b::Sample> rows(batch);
    bool valid = true;
    for (int i = 0; i < total; i += batch) {
        int n = std::min(total - i, batch);
        if (!input.read(reinterpret_cast<char *>(u.data()), n * stride)) {
            throw std::runtime_error("short input");
        }
        prepare(u, x, side, n, det);
        for (int k = 0; k < n; ++k) {
            rows[k] = {uint64_t(i + k + 1), 1, {3, uint64_t(side), uint64_t(side)}};
        }
        valid &= measure(session, direct, mem, det, i, n, batch, x, rows);
        if (i % 100 == 0) {
            std::cout.flush();
        }
    }
    return valid ? 0 : 2;
} catch (std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
}
