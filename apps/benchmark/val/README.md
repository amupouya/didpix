# Direct runtime check

This opt-in client verifies raw tensor parity. It does not evaluate labels.
Use the [pinned image archives and ONNX files](../../autolabel/val/README.md)
and verify their [digests](../../autolabel/val/inputs.sha256). The application
has no dependency on AutoLabel or this driver.

Activate the Python 3.12 environment with the [validation dependencies](../../../val/README.md).
In the native checkout, select a build with ONNX Runtime. Prepare about 3 GiB
of local data once, using a fresh output directory.

```sh
cmake -S . -B build/release -DDIDPIX_BUILD_VAL=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target val_benchmark --parallel 1
python apps/benchmark/val/prepare.py build/val/inputs build/val/paired
cd build/val/paired
ln -s ../inputs/mobile.onnx ../inputs/tiny.onnx .
../../release/val/val_benchmark classify cpu 3925 > classify.txt
../../release/val/val_benchmark detect cpu 5000 > detect.txt
```

For a CUDA build, select `gpu` for strict CUDA or `hybrid` for explicit
partitioning. Unsupported placement fails startup. One prepared session
per client uses the same model, provider settings, CPU thread count,
float32 input bytes and preallocated host output. The classifier uses
batches of eight and a final five. Detection has a fixed batch of one.

Each line records the first zero-based input offset, real count, DidPix
nanoseconds, direct runtime nanoseconds, mismatch count and element count.
The ID files map offsets to source images and prepared data digests.
Four untimed warmups precede alternating call order. The DidPix call
includes named binding checks and recording the execution interval.
Both clients return usable output to host memory. Image reading, packing,
output allocation and numerical checks are outside the timed calls.
Exit status 2 reports any unequal or nonfinite value. A single pass is
descriptive evidence. Use independent paired rounds and a separate A/A
control for a claim about a configuration change.
