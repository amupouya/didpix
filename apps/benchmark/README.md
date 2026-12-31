# DidPix Benchmark

Use one fixed workload to compare configurations, measure delivered work
and check output quality. The C++20 library takes prepared workers and
returns evidence in memory. The caller chooses storage and controls the
lifetime of borrowed sessions and buffers.

[Example](#run-an-experiment) · [Measurement rules](#read-the-result) ·
[Direct ONNX check](val/README.md) · [Engineering measurements](../../docs/benchmarks/apps/benchmark.md)

## Build

Link `didpix::apps.benchmark`. The report codec uses the header-only
nlohmann JSON library privately. The following commands assume an activated
Python 3.12 environment. You can also set `DIDPIX_BENCHMARK_JSON_INCLUDE`
to a directory containing `nlohmann/json.hpp`.

```sh
uv pip install --target "$VIRTUAL_ENV/opt/benchmark-json" nlohmann_json==3.12.0
cmake -S . -B build/benchmark/offline -DDIDPIX_COMPONENTS=apps.benchmark \
  -DDIDPIX_BENCHMARK_LIVE=OFF -DDIDPIX_WITH_ORT=OFF -DDIDPIX_WITH_CUDA=OFF
cmake --build build/benchmark/offline --target didpix_apps.benchmark_tests --parallel 1
ctest --test-dir build/benchmark/offline -R '^apps[.]benchmark[.]' --output-on-failure
```

Include `<didpix/apps/benchmark/saved.hpp>` for planning, callbacks,
comparison and offline reports. For prepared models and prediction, enable
`DIDPIX_BENCHMARK_LIVE` and follow the [native build guide](../../docs/tutor/build.md).
Include `<didpix/apps/benchmark.hpp>` in that build.

## Run an experiment

This example measures an in-memory operation over 10,001 ordered samples.
A batch width of 32 leaves 17 real rows in the last call. Moving the plan
transfers the sample manifest to the experiment.

```cpp
#include <didpix/apps/benchmark/saved.hpp>
#include <array>
#include <iostream>

namespace bm = didpix::apps::benchmark;

int main() {
    bm::Spec spec;
    spec.model = "row-sum-v1";
    spec.build = "example";
    spec.hardware = "local";
    spec.runtime = "C++20";
    spec.device = "cpu";
    spec.precision = "u64";
    spec.batch = 32;
    spec.scope = bm::Scope::end_to_end;
    spec.preprocessing = "ordered-ids";
    spec.postprocessing = "sum";

    bm::Workload inputs{"sequence", true, 17, {}};
    for (uint64_t id = 1; id <= 10001; ++id) {
        inputs.samples.push_back({id, 1, {1}});
    }
    const std::array cases{spec};
    auto plan = bm::plan(std::move(inputs), cases, {.warmups = 2, .blocks = 6});
    uint64_t sum = 0;
    auto experiment = bm::run(std::move(plan), [&](size_t, size_t) {
        return bm::Worker{[&](bm::Call call) {
            uint64_t local = 0;
            for (const auto &row : call.rows) {
                local += row.id;
            }
            if (call.phase == bm::Phase::steady) {
                sum += local;
            }
        }};
    });
    const auto &result = experiment.runs.at(0);
    const auto totals = bm::summarize(experiment.workload, result.blocks);
    if (!result.issue.empty() || sum != 6ULL * 10001 * 10002 / 2 || totals.incomplete) {
        return 1;
    }
    bm::Report report{std::move(experiment), {}, {"row-sum-check"}};
    std::cout << bm::html(bm::read(bm::json(report)));
}
```

The example uses a single worker. A concurrent factory must supply independent
mutable state for every lane. A worker receives the exact ordered subspan,
the requested phase, cancellation token, monotonic clock and trace. Return
with empty receipts only after every row completes. For partial delivery,
fill one receipt per offered row, including rejected or dropped rows.

## Choose a boundary

| Scope | Start and finish | Relevant API |
| --- | --- | --- |
| Model | Prepared named bindings through usable outputs | `identify`, `dispatch`, `resident` |
| Pipeline | Encoded or prepared inputs through interpreted predictions | `pipeline` with a decoder or a span of requests |
| End to end | Declared queue, storage, processing, rendering or delivery boundaries | `Worker`, `Trace`, `Receipt` |

Create the session in the factory or borrow an existing one. The factory
runs once per worker per configuration. Only set `fresh` when the worker
has no invocation history. Supply read and construction times when you
measured them. A cold trial needs a new session and a separate experiment.
The library never changes system caches. The release time covers resources
owned by the worker closures.

For a detector, keep each decoded image alive until prediction returns.
The prepared path preserves row IDs and skips media decoding. The optional
render callback runs inside the measurement. Supply explicit preprocessing
and postprocessing identifiers for both pipeline and end-to-end runs.

For a tensor model, use the index of the input with a leading batch dimension.
Use `std::nullopt` for one unbatched example. A GPU session using host buffers
may include transfers. Resident bindings use caller-owned device storage.
A provider name cannot establish individual operator placement. A device
interval needs independently synchronized event evidence.

## Read the result

- A block is a full pass. One first call and all warmups are recorded
  separately for every worker. Throughput divides completed units by outer
  steady wall time, so overlapping stages count once.
- Request latency requires explicit delivery receipts. Batch duration and
  wall time per item are separate quantities. Every duration is in nanoseconds.
  Nearest-rank P95 requires 200 completed samples and P99 requires 1,000.
- The monitor hook returns a block finalizer. Use distinct sources for
  process RSS, allocated bytes, reserved bytes and device-wide usage.
  Positive polling periods describe sampled peaks. Exact allocator high
  water uses period zero. An unmeasured counter remains absent.
- Put an identical configuration in a separate case for an A/A control.
  Specify its index in `Requirements::control`. Declare every permitted
  change in `allowed`. Cases run in alternating order. The protocol limits
  the total retained batch observations. Excluded configurations keep a reason.
- Run `check` outside the timer for each aligned raw output. Different models
  require the same referenced evaluation split, metric and protocol. The
  minimum quality setting can explicitly permit a quality trade-off.
- Time and throughput ratios both use candidate divided by baseline. A lower
  time ratio and a higher throughput ratio favor the candidate. At least
  five complete pairs support a 2,000-draw block bootstrap. A directional
  verdict requires the interval to clear the largest observed absolute A/A
  time-ratio deviation from one. The interval describes this experiment only.
- Serializing a report stores the manifest, settings, per-block evidence,
  startup history, quality evidence and comparison rules. Use opaque aliases
  for hardware, models and external evidence. Never pass sensitive text in
  a public identifier. Review the report before sharing. The reader defaults
  to a 64 MiB input limit. The HTML has no scripts or network dependencies.
