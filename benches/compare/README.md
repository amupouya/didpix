# Native comparisons with external tools

This optional client compares public C++ operations with calls to independent tools.
It runs outside the normal kernel and scenario suites. No external Python package
is linked into a production target. Times describe the clients and versions used.

## Build and data

Use a Python 3.12 virtual environment and the [native build prerequisites](../../docs/tutor/build.md).
Run these commands from the checkout root. The full comparison needs the image
codecs, COCO adapter, Cleaner, Converter and the ONNX validation drivers.

```sh
cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release \
  -DDIDPIX_BUILD_BENCHES=ON -DDIDPIX_BUILD_VAL=ON -DDIDPIX_WITH_ORT=ON \
  -DDIDPIX_BENCHMARK_LIVE=ON -DDIDPIX_AUTOLABEL_LOCAL=ON
cmake --build build/release --parallel 1 --target compare_native val_autolabel val_benchmark
export DIDPIX_COMPARE_NATIVE="$PWD/build/release/benches/compare/compare_native"
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1 MKL_NUM_THREADS=1
```

Use the [validation inputs and pinned weights](../../apps/autolabel/val/README.md).
Follow the [paired runtime preparation](../../apps/benchmark/val/README.md) once
to create `build/val/paired`, including the two model links. For AutoLabel,
[collect frozen evidence](../../val/README.md) before running the comparison.
Use a CPU build of Torch and a compatible torchvision wheel for reference NMS.
Ultralytics is an optional external comparison process. Check the terms of
the tools, datasets and weights you choose to use.

The following example isolates packages that require different NumPy or
OpenCV versions. Use an activated virtual environment. The validation pins
give a starting environment. Record the actual OpenCV version in each worker
when comparing with the [published measurements](../../docs/benchmarks/comparisons.md).

```sh
opt="$VIRTUAL_ENV/opt"
uv pip install --target "$opt/compare" -r val/requirements.txt tifffile
uv pip install --target "$opt/compare-torch" ultralytics==8.4.266 torchvision --torch-backend=cpu
uv pip install --target "$opt/compare-aug" albumentations==2.0.8
uv pip install --target "$opt/compare-fo" fiftyone==1.22.1 'setuptools<81'
uv pip install --target "$opt/compare-dm" datumaro==1.13.15
export PYTHONPATH="$opt/compare:$opt/compare-torch"
python -m unittest discover -s benches/compare
```

## Run

Use a new fixture directory. Preparing images reads the 5,000 ordered COCO
frames. The main suite uses the first 64, a tiled grayscale mosaic of the first
100, and 1,024 real annotations rasterized at 256 × 256. The full catalog and
conflict scans use all COCO annotations. The separate stream check processes
every frame, including the last eight.

```sh
q="$PWD/build/comparisons"
mkdir -p "$q"
python benches/compare/prepare.py build/val/paired/coco.bgr \
  build/val/inputs/instances_val2017.json "$q/data"
python benches/compare/run.py "$DIDPIX_COMPARE_NATIVE" "$q/data" "$q/final.json" \
  --repeat 7 --path "fiftyone=$opt/compare-fo" --path "datumaro=$opt/compare-dm" \
  --path "albumentations=$opt/compare-aug"
python benches/compare/stream.py "$DIDPIX_COMPARE_NATIVE" build/val/paired/coco.bgr "$q/volume.json"
python benches/compare/autolabel.py build/release/val/val_autolabel \
  build/val/autolabel/detect.npz build/val/inputs/instances_val2017.json "$q/autolabel.json"
```

Use `--only cast mask` or another task list for focused runs with fewer
providers. Keep partial runs separate. Use an idle machine and the same CPU
affinity for both workers. The client sets common thread limits to one.
FiftyOne runs with database services disabled. Use `--scratch` on the stream
client to select a temporary directory for bounded outputs.

For the complete report, build the [paired ONNX client](../../apps/benchmark/val/README.md)
twice, with CPU and CUDA providers respectively. Set `cuda_driver` to the
absolute path of the CUDA-enabled Release executable and select the matching
runtime libraries. The hybrid setting permits CPU placement explicitly.

```sh
cpu_driver="$PWD/build/release/val/val_benchmark"
(
  cd build/val/paired
  "$cpu_driver" classify cpu 3925 > "$q/classify-cpu.txt"
  "$cpu_driver" detect cpu 5000 > "$q/detect-cpu.txt"
  "$cuda_driver" classify hybrid 3925 > "$q/classify-hybrid.txt"
  "$cuda_driver" detect hybrid 5000 > "$q/detect-hybrid.txt"
)
python benches/compare/report.py "$q"
```

Open `index.html` in the results directory. The renderer checks every expected
comparison, batch boundary and raw ONNX mismatch count. Missing profiles
stay incomplete. It never marks an absent device as a pass.

## Interpret the measurements

- The runner starts a dedicated worker per implementation, warms both and
  alternates order. It checks the complete flat output after every operation.
  Disk transfer, startup and validation are outside the clock. The COCO
  indexing case includes opening the annotation file. Peak RSS includes
  runtime imports, source buffers, output and worker scratch, in separate processes.
- Conversion uses distinct, prepared destinations. Dense IoU returns a full
  float64 matrix. Native timing includes extracting IoU from overlap records.
  The report includes the cost of the Python interfaces for external clients.
- Mask output contains count, four bounds and two center coordinates. TIFF
  reads one uncompressed 4,160-square page. Flip uses the same pixels for all
  implementations. The direct C++ control links the same OpenCV as DidPix.
- COCO indexing returns annotation counts sorted by image ID, including
  negatives. Datumaro additionally constructs annotations. Conflict screening
  counts earlier same-class boxes with IoU strictly above 0.9 per image.
  It identifies review candidates, not confirmed duplicate labels.
- Exact hash pairing uses one million synthetic keys and 100,000 injected
  copies. The NumPy comparator checks the maximum multiplicity of two. Cleaner
  supports larger groups, comparison limits and Hamming radii. No image hashing
  or pixel confirmation is timed by this case.
- The stream includes PNG decode, horizontal reflection, scaling by 1/255 and
  packing RGB float32 planes. The OpenCV + NumPy client combines reversal and
  channel selection as a strided input to a single multiply. Image encoding,
  host storage and model dispatch are excluded.
- AutoLabel uses a frozen calibration threshold. Its AP comparison isolates
  postprocessing. It cannot establish new-model or unseen-dataset accuracy.
  Full runtime rows use a prepared session per client and compare every host
  output. A single paired pass does not establish a repeatable runtime advantage.
