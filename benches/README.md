# Native benchmarks

Each implemented app and module owns its `benches/` directory next to
`tests/`. A benchmark executable depends only on the selected component,
its providers and Google Benchmark. Production libraries never link to the
measurement harness.

## Build

Install [Google Benchmark](https://github.com/google/benchmark) 1.8 or later
in a local prefix. Use the same compiler, provider configuration, CPU
affinity and build type for both versions. From the repository root, with
the local Python 3.12 environment active, run

```sh
cmake --preset release -DDIDPIX_BUILD_BENCHES=ON \
  -Dbenchmark_DIR="$VIRTUAL_ENV/opt/benchmark/lib/cmake/benchmark"
cmake --build --preset release --target benches --parallel 1
python benches build/release
```

For one target, build `bench.apps.review` or `bench.modules.buf` and pass
`--only 'bench[.]apps[.]review$'` or `--only 'bench[.]modules[.]buf$'`
to the runner. You can also run the executable directly with
`--benchmark_filter`. A selective component build exposes only available
families. Building a library alone never builds the benchmark executable.

## Two measurements

* **Kernel runs** use prepared inputs and a result check. Each benchmark
  verifies a known invariant during warmup and measurement. Names carry
  input dimensions. PNG cases use side length in pixels and a storage flag
  of 0 for memory and 1 for an already open file. These measure a warm file
  path. Review queue flags select uniform (0) or ranked (1) sampling.
  The atomic writer uses a private scratch directory and wall time.
* **Scenarios** time every enabled GoogleTest case from setup through teardown.
  They include input preparation, assertions, exceptions and any I/O in
  the test. Process startup and discovery stay outside the sample. The
  first repetition is a warmup. Its failure still invalidates the run.
  Use these results to locate expensive workflows. A scenario time cannot
  establish the speed of a particular algorithm.

Enable tests in the same build to collect scenarios. For example, an
independent buffer build needs only the buffer component and test tools.

```sh
cmake -S . -B build/buf-perf -DCMAKE_BUILD_TYPE=Release \
  -DDIDPIX_COMPONENTS=buf -DDIDPIX_BUILD_TESTS=ON -DDIDPIX_BUILD_BENCHES=ON \
  -Dbenchmark_DIR="$VIRTUAL_ENV/opt/benchmark/lib/cmake/benchmark"
cmake --build build/buf-perf --parallel 1
python benches build/buf-perf --scenarios --repeat 5
python benches build/buf-perf --scenarios --file batch.cpp --output build/buf-perf/batch
```

`--only` selects test executables. `--file` filters their reported cases.
CUDA-only files require a CUDA test build and a compatible device. A missing
executable, skipped case, wrong result or incomplete set of repetitions
returns an error. The runner writes separate HTML and JSON reports for
the run, each target and each scenario source under the build directory.
An explicit `--output` sets a separate destination.

## Paired comparisons

Use the same benchmark sources for both builds. Keep the two sets of
executables in separate build trees, with their corresponding libraries.
For a regression budget of 5 percent, run

```sh
python benches build/release --baseline build/before/benches \
  --repeat 9 --seconds 0.03 --max-regression 5 --output build/comparison
```

The runner alternates execution order for successive pairs. It requires
matching case names, computes each candidate time divided by its paired
baseline and reports the median change. A positive change means more time.
The output includes raw CPU and elapsed times, iteration counts, throughput,
median absolute deviation and the number of slower pairs. The budget is
optional and applies only to the benchmark command. Timing never determines
a correctness test result. Inspect the distribution and repeat noisy
measurements before accepting or reverting an optimization.

## Adding coverage

A registered C++ test source automatically contributes all its cases to
the scenario report. For an isolated kernel, add a C++ file in the
component's `benches/` directory. Module filenames match the linked
family, such as `modules/geo/benches/boxes.cpp`. App files share the
app's public interface. Separate preparation from the timed loop, choose
several sizes and verify an expected result that does not depend on the
implementation under test. Declare additional fixture dependencies only
on the benchmark target.
