# Quality validation

`val` measures predictions against labels on the same examples for every method.
[Benchmarks](../benches/README.md) measure cost. Neither measurement can substitute for the other.

Each app owns a flat `apps/<app>/val/` suite with a CMake driver, collection,
scoring and regression tests. The shared runner discovers suites, records driver
and evidence hashes and renders an offline report. The C++ driver reads only
model evidence. Labels stay with the evaluator. No model runtime, Python tooling
or dataset is added to the library by enabling validation.

## Run AutoLabel

Start in the core checkout with a Python 3.12 virtual environment activated.
Use a separate target inside the environment to keep OpenCV 4's ML module
isolated from other installations. Configure the normal [native dependencies](../docs/tutor/build.md)
before enabling the optional driver. The following commands assume a
single-configuration generator and a shell on Linux.

```sh
uv pip install --target "$VIRTUAL_ENV/opt/didpix-val" -r val/requirements.txt
export PYTHONPATH="$VIRTUAL_ENV/opt/didpix-val"
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1
cmake -S . -B build/release -DDIDPIX_BUILD_VAL=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target val_autolabel --parallel 1
python val autolabel --collect
python val autolabel
```

The first command that runs the suite reads [local inputs](../apps/autolabel/val/README.md)
and prepares evidence. Use `--collect --cuda` with the matching GPU edition of
ONNX Runtime in place of its CPU package and the corresponding CUDA libraries.
The requested provider must be active. Runtime shape operations can still run on CPU.
The second invocation rescans the saved output without running a model.
Use `--inputs`, `--output` and `--build` to change the defaults.
Use a fresh output directory when changing an experiment. A failed command
does not certify previously generated files.

Inspect `build/val/autolabel/report.html` and `results.json` together with
`evidence.json` and the calibration policies. The files are local build outputs.
The runner never uploads data, downloads models or changes source annotations.

Run the paired fixtures after building the driver.

```sh
export PYTHONPATH="$PYTHONPATH:val:apps/autolabel/val"
python -m unittest discover -s val/tests
python -m unittest discover -s apps/autolabel/val
```

For the [external AutoLabel datasets](../apps/autolabel/val/README.md#frozen-external-evaluation),
add `--holdout` to both collection and replay. This keeps the original
calibration run and the fixed external evaluation in separate directories.

For the [extended AutoLabel checks](../apps/autolabel/val/extended/README.md),
use `--extended` instead of `--holdout`. This suite adds CLIP, SlimSAM,
ShapeNetPart and MOT17. Its output lives in `build/val/autolabel/extended`.
