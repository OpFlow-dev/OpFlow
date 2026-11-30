<div align="center">
  <img width="800px" src="doc/assets/opflow_banner_slice.png" alt="OpFlow banner">
  <h3> <a href="https://opflow.cc/"> HomePage </a> | <a href="https://opflow.cc/doc"> Document </a> | <a href="README_zh.md"> 中文介绍 </a> </h3>
</div>

[![Latest Release](https://img.shields.io/github/v/release/OpFlow-dev/OpFlow?color=blue&label=Latest%20Release)](https://github.com/OpFlow-dev/OpFlow/releases/latest)
[![License](https://img.shields.io/badge/license-MPL--2.0-blue)](https://github.com/OpFlow-dev/OpFlow/blob/master/LICENSE)
[![Downloads](https://img.shields.io/github/downloads/OpFlow-dev/OpFlow/total?color=blue&label=Downloads)](https://github.com/OpFlow-dev/OpFlow/releases/latest)

## Overview

**OpFlow** (运筹) is an embedded domain specific language (EDSL) for partial differential equation (PDE) solver composing.
It adopts the meta programming facilities provided by modern C++ extensively to provide an expressive front-end user
interface. With **expression templates** and **stencil auto-generation**, OpFlow is able to perform both **explicit** expression
evaluation and **implicit** linear system solving. With isolated expression, operator & evaluation engine's implementation,
OpFlow makes the algorithm, data structure and execution scheduler fully decoupled. OpFlow's advantages are:

- **Fully static**. No dynamic dispatching on the critical path
- **Zero-cost abstraction**. All operations are well-defined at compile time and force inlined
- **Automatic parallelization**. Partition & evaluation of expressions are automatically parallelized by user defined strategies
- **Implicit equation solving**. OpFlow can solve arbitrary user provided implicit equations as long as they are well-defined
- **Header only & C++ embedded**. OpFlow itself is header-only and embedded in C++. It's straight forward to integrate
  OpFlow into existing numerical codes
- **Mathematical API notations**. The front-end interface of OpFlow is very similar to mathematical notations. Little
  language noise will occur while writing equations
- **Proper level of abstraction**. OpFlow tries to eliminate the need to write bare schemes while keeping all the
  transformations & operations performed at the front-end. It's straight forward to see how each term is discretized,
  while keeping all expressions in a unified fashion. This is different from packing all things into modules, or
  looping over each element on the front stage.

## Examples
[<img src="doc/03_Examples/assets/weno.gif" height="192px">](examples/CONV1D/CONV1D.cpp)
[<img src="doc/03_Examples/assets/heattransfer.gif" height="192px">](examples/FTCS2D/FTCS-OMP.cpp)
[<img src="doc/03_Examples/assets/liddriven.gif" height="192px">](examples/LidDriven/LidDriven2D.cpp)
[<img src="doc/03_Examples/assets/amrls.gif" height="192px">](examples/LevelSet/AMRLS.cpp)

## Quick start

OpFlow requires C++26, a matching C++ standard library, and CMake 4.0.2 or newer on Linux or macOS.
Dependencies come from Conda. HDF5 and VTK I/O are always enabled.

The public `opflow-dev` OpFlow packages still have known migration defects.
The following commands require a corrected release that has passed the installed-consumer checks.
Until publication, follow the [source-build instructions](doc/00_Overview/installation.rst) with validated dependencies or locally rebuilt packages.

The commands below use Linux x86_64 compiler packages.
On Apple Silicon, replace `gcc_linux-64 gxx_linux-64` with `clang_osx-arm64 clangxx_osx-arm64` in both commands.
Activate the environment after installation to set `CC` and `CXX` to the Conda compilers.

For a package without MPI or OpenMP:

```bash
conda create -n opflow --override-channels -c opflow-dev -c conda-forge \
    'opflow=*=mpi_nompi_openmp_off_*' 'cmake>=4.0.2' ninja gcc_linux-64 gxx_linux-64
conda activate opflow
```

For Open MPI with OpenMP, use a separate environment:

```bash
conda create -n opflow-mpi --override-channels -c opflow-dev -c conda-forge \
    'opflow=*=mpi_openmpi_openmp_on_*' 'cmake>=4.0.2' ninja gcc_linux-64 gxx_linux-64
conda activate opflow-mpi
```

Link your CMake application to `opflow::opflow` with `find_package(opflow CONFIG REQUIRED)`.
The [installation guide](doc/00_Overview/installation.rst) includes the complete consumer configuration,
source builds, example commands, and variant requirements.

## Installation

Maintain dependency recipes in [OpFlow-dev/third-party](https://github.com/OpFlow-dev/third-party).
The local OpFlow package recipe is in [conda/recipe](conda/recipe).
See the [installation guide](doc/00_Overview/installation.rst) to build and test a local package before publication.


## Acknowledgement
I specially thank the JetBrains company to provide a free [Open Source development license](https://jb.gg/OpenSourceSupport) to support the
development of OpFlow. CLion is a great cross-platform IDE for C/C++ development. I highly recommend you to try OpFlow out with it.

<img src="https://resources.jetbrains.com/storage/products/company/brand/logos/jb_beam.png" alt="JetBrains Logo (Main) logo." height="192px">
