# DidPix workflows

A module provides an operation such as clipping a box. An app decides when
to use that operation and what the result means for a task. A client presents
the result through a terminal, an API or an editor. The host application owns
project persistence, including autosave, conflict checks against saved revisions
and recovery after a restart. Workflows accept inputs in memory.

**Status · dev** — The 16 directories below contain CMake declarations of
allowed dependencies. They do not create build targets or executables yet.

## Example · Doctor

Suppose a label extends outside an image. Geometry can compute the visible
fraction, and the annotation module can identify the object and its label.
Doctor would combine those answers with the sample ID, report the issue and
offer a repair preview. The user could inspect the finding before applying a
change. The same geometry operation remains available to other workflows.

## Planned tools

| Tool | Question it helps answer |
| --- | --- |
| [Explorer](explorer) | Which samples match this selection and what do they look like? |
| [Doctor](doctor) | Which labels, files or split assignments need investigation? |
| [Converter](converter) | What will be lost when moving between formats? |
| [Splitter](splitter) | Can related records stay together while classes remain balanced? |
| [Cleaner](cleaner) | Which duplicates or poor-quality samples should be quarantined? |
| [Annotator](annotator) | How can I edit, undo and resume work on a label? |
| [AutoLabel](autolabel) | Which model suggestions are still valid for this revision? |
| [Review](review) | Which disagreements need a second opinion? |
| [Playground](playground) | How does a sequence of operations affect this sample? |
| [Augmentor](augmentor) | Which objects survive a randomized transformation, and why? |
| [PixelProbe](probe) | Which preprocessing steps could explain this tensor? |
| [Model Inspector](inspector) | What inputs, outputs and runtime constraints does the model declare? |
| [Inference Playground](inference) | How do predictions change with the source or threshold? |
| [Benchmark](benchmark) | Where does a model workload spend time and memory? |
| [Evaluator](evaluator) | Which samples account for a change in a metric? |
| [Pipeline Debugger](debugger) | At which recorded stage did two runs first diverge? |

An app can use its declared [modules](../modules). Modules remain independent
of apps. When two tools need the same operation, they use its owning module
directly. The [architecture tests](../tests/architecture) check dependency
boundaries, including calls between apps.

[Back to DidPix](../README.md)
