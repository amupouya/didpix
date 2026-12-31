# Build and replay a pipeline

[Tutorial](README.md) · [Benchmark reports](../benchmarks/README.md)

Select `-DDIDPIX_COMPONENTS=pipe` to build all eleven families or select a
single component such as `pipe.graph`. A graph can be validated without image
codecs, OpenCV or a model runtime.

| Task | C++ targets |
| --- | --- |
| Check ports, bypasses and branches, then plan buffer lifetimes and preview regions | `didpix::pipe.graph`, `didpix::pipe.plan` |
| Draw parameters per sample or synchronized group and seal them for replay | `didpix::pipe.sample`, `didpix::pipe.replay` |
| Track coordinates, apply 2D and 3D operations and measure transformed labels | `didpix::pipe.map`, `didpix::pipe.image`, `didpix::pipe.spatial`, `didpix::pipe.labels` |
| Capture evidence, execute a prepared plan and deliver results in order | `didpix::pipe.trace`, `didpix::pipe.run`, `didpix::pipe.batch` |

The [crop example](../../modules/pipe/tests/run_image.cpp) replays a 30 × 120 window
on a 100 × 120 image. Four of twelve boxes fall below 70% visibility. Lowering
the threshold to 40% drops only the last two. The second decision uses the
stored measurements and leaves the cropped pixels untouched.

Use `Runner::resolve` once for a fresh variation. `Runner::run` consumes the
recorded values without sampling. Exact replay checks the supplied input,
calibration, operation and settings revisions. Callers must version their
settings when a kernel or coordinate convention changes. Matching revisions
do not guarantee bitwise equality across backends.

[Batch execution](../../modules/pipe/include/didpix/pipe/batch.hpp) defaults to
one worker and offline delivery. A slow sink holds its slot. For a live burst,
choose which end to drop when the queue or byte budget fills. Receipts retain
the submitted ID and time. The logical byte budget covers planned storage,
identity copies and trace data. Account separately for provider allocations
and outputs retained beyond the callback.

[Plan::retained()](../../modules/pipe/include/didpix/pipe/plan.hpp) counts
the declared output payload once per shared stage buffer. A small terminal
output releases an oversized intermediate slot before writing its result.
For dynamic shapes, budget for the declared maximum even when the actual
output is smaller. Allocator overhead is outside this count.
