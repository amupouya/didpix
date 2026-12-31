# Contributing to DidPix

[Install](docs/tutor/install.md) · [Component catalog](docs/tutor/components.md) · [Benchmarks](benches/README.md) · [Security](SECURITY.md)

Bug reports, small corrections, examples and measured performance improvements
are welcome. Search [existing issues](https://github.com/amupouya/didpix/issues)
first. For a new public API or dependency, describe the use case, affected
targets and expected behavior before preparing a large change.

## Report a problem

- [Bug or slowdown](https://github.com/amupouya/didpix/issues/new?template=bug_report.yml) — provide the commit, environment, exact command, input and expected result.
- [Documentation](https://github.com/amupouya/didpix/issues/new?template=documentation.yml) — link the page and show where the instructions diverge from your result.
- [Feature](https://github.com/amupouya/didpix/issues/new?template=feature_request.yml) — give a concrete workload, constraints and an example of a successful result.

Use a minimal synthetic input when the original data is private. Strip tokens,
local paths, identifiable images and private model metadata from logs. Follow
[security reporting](SECURITY.md) for suspected vulnerabilities.

## Build a first change

Fork the repository. Create a topic branch from the latest `main` in your
fork. Use CMake 3.25+ and a C++20 toolchain. The following commands build the
portable selection with tests. An installed GoogleTest package works offline.
Otherwise CMake downloads the pinned source during configuration.

```sh
cmake --preset portable -DDIDPIX_BUILD_TESTS=ON
cmake --build --preset portable --parallel 2
ctest --test-dir build/portable -C Release --output-on-failure --no-tests=error
```

For a fast iteration on one family, use the test label. Include the
architecture checks when changing dependencies.

```sh
ctest --test-dir build/portable -C Release -L "^geo[.]boxes$" --no-tests=error --output-on-failure
ctest --test-dir build/portable -C Release -L "^architecture$" --no-tests=error --output-on-failure
```

For other components use a separate build tree and the [dependency guide](docs/tutor/build.md).
See [native CI](.github/workflows/native.yml) for the portable build, test,
installation and consumer checks on Linux, macOS and Windows. Push and pull
request jobs use the standard macOS Intel runner. Maintainers can choose
Apple silicon (`macos-latest`) or Intel from **Actions → Native → Run workflow**.

## Where a change belongs

| Change | Location | What to check |
| --- | --- | --- |
| Reusable C++ operation | `modules/<domain>/` | Input bounds, units, ownership, cancellation and errors |
| Workflow policy | `apps/<name>/` | Caller decisions, source identity and failure behavior |
| Public contract | The component's `include/didpix/` | Standalone include, CMake target and a small example |
| Implementation | The component's `src/` | Keep helpers private and avoid unnecessary reads and copies |
| Correctness and cost | Matching `tests/<file>.cpp` and `benches/<file>.cpp` | Independent reference and prepared workload |
| Model or data comparison | [Validation](val/README.md) | Fixed inputs, revisions, metrics, excluded cases and limitations |

Modules provide reusable operations. Applications consume modules and do not
depend on one another. Keep storage policy and publication in the host.
Declare dependencies in the owning CMakeLists.txt. A new component needs an
explicit target and a test. Keep optional SDK headers out of public interfaces.

## Verify the result

- For a fix, reproduce the original failure. Check a known answer or an
  independent reference. Include boundaries, invalid input and a representative
  batch where applicable.
- For a performance claim, compare equivalent inputs and outputs on the same
  machine. Report build settings, repetitions, variability and any regressions.
  Keep timing thresholds out of correctness tests. The [runner guide](benches/README.md)
  distinguishes isolated operations from complete scenarios.
- For an API or installation change, test a [separate consumer](examples/clip)
  against an installed SDK. Update the [tutorial](docs/tutor/README.md) and
  [component list](docs/tutor/components.md) when applicable.
- Format changed C++ files with the repository's [.clang-format](.clang-format).
  Check the patch with `git diff --check`. Keep build outputs, downloaded
  weights and private data outside the patch.

## Open a pull request

Target `main`. Keep the patch focused on one problem and explain the observable
difference. Link the issue if one exists. List commands run, results and
platforms or providers you could not test. Review generated changes with the
same care as handwritten code. Mention any material tool assistance and how
you verified the result.

Contributions are distributed under the [MIT license](LICENSE). Only submit
material you have the right to contribute. Document the origin and license
of any third-party material in [third-party notices](THIRD_PARTY.md).
