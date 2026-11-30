<div align="center">
  <img width="800px" src="doc/assets/opflow_banner_slice.png" alt="OpFlow banner">
  <h3> <a href="https://opflow.cc/"> 主页 </a> | <a href="https://opflow.cc/doc"> 文档 </a> | <a href="README.md"> English </a> </h3>
</div>

[![最新版本](https://img.shields.io/github/v/release/OpFlow-dev/OpFlow?color=blue&label=Latest%20Release)](https://github.com/OpFlow-dev/OpFlow/releases/latest)
[![许可证](https://img.shields.io/badge/license-MPL--2.0-blue)](https://github.com/OpFlow-dev/OpFlow/blob/master/LICENSE)
[![下载次数](https://img.shields.io/github/downloads/OpFlow-dev/OpFlow/total?color=blue&label=Downloads)](https://github.com/OpFlow-dev/OpFlow/releases/latest)

## 概述

**OpFlow** (运筹) 是一个面向偏微分方程(PDE)求解器开发的嵌入式领域特定语言(EDSL)。它深度应用现代C++元编程技术，提供富有表现力的前端接口。通过**表达式模板**和**模板元编程**技术，OpFlow支持**显式**表达式求值与**隐式**线性系统求解。通过解耦表达式、算子及求值引擎的实现，OpFlow实现了算法、数据结构与执行调度的完全分离。其核心优势包括：

- **完全静态**：关键路径零动态调度开销
- **零成本抽象**：所有操作在编译期明确定义并强制内联
- **自动并行化**：基于用户定义策略自动并行化表达式分区与求值
- **隐式方程求解**：支持任意定义良好的隐式方程求解
- **仅头文件 & 原生C++嵌入**：纯头文件实现，与C++生态无缝集成
- **数学化API设计**：前端接口高度贴近数学表示法，最小化语言噪声
- **精准抽象层级**：在避免底层编码的同时，保持所有转换操作在前端可见，离散化过程直观透明

## 示例
[<img src="doc/03_Examples/assets/weno.gif" height="192px">](examples/CONV1D/CONV1D.cpp)
[<img src="doc/03_Examples/assets/heattransfer.gif" height="192px">](examples/FTCS2D/FTCS-OMP.cpp)
[<img src="doc/03_Examples/assets/liddriven.gif" height="192px">](examples/LidDriven/LidDriven2D.cpp)
[<img src="doc/03_Examples/assets/amrls.gif" height="192px">](examples/LevelSet/AMRLS.cpp)

## 快速开始

OpFlow 在 Linux 和 macOS 上需要支持 C++26 的编译器、匹配的 C++ 标准库，以及 CMake 4.0.2 或更新版本。
依赖由 Conda 提供，HDF5 和 VTK I/O 始终启用。

`opflow-dev` 公开频道中的 OpFlow 包仍有已知迁移缺陷。
以下命令以修复版本已发布且通过安装后消费者检查为前提。
在发布完成前，请按[源码构建指南](doc/00_Overview/installation.rst)使用已验证的依赖或本地重建的包。

以下命令使用 Linux x86_64 的编译器包。
在 Apple Silicon 上，请将两条命令中的 `gcc_linux-64 gxx_linux-64` 替换为 `clang_osx-arm64 clangxx_osx-arm64`。
安装完成后激活环境，使 `CC` 和 `CXX` 指向 Conda 编译器。

安装不启用 MPI 和 OpenMP 的包：

```bash
conda create -n opflow --override-channels -c opflow-dev -c conda-forge \
    'opflow=*=mpi_nompi_openmp_off_*' 'cmake>=4.0.2' ninja gcc_linux-64 gxx_linux-64
conda activate opflow
```

如需 Open MPI 和 OpenMP，请创建独立环境：

```bash
conda create -n opflow-mpi --override-channels -c opflow-dev -c conda-forge \
    'opflow=*=mpi_openmpi_openmp_on_*' 'cmake>=4.0.2' ninja gcc_linux-64 gxx_linux-64
conda activate opflow-mpi
```

在 CMake 项目中用 `find_package(opflow CONFIG REQUIRED)` 查找包，并链接 `opflow::opflow`。
[安装指南](doc/00_Overview/installation.rst)包含完整的消费者配置、源码构建、示例运行命令和变体要求。

## 安装

依赖配方由 [OpFlow-dev/third-party](https://github.com/OpFlow-dev/third-party) 维护。
OpFlow 自身的本地打包配方位于 [conda/recipe](conda/recipe)。
发布前的本地构建和检查步骤见[安装指南](doc/00_Overview/installation.rst)。

## 致谢
特别感谢JetBrains提供免费的[开源开发许可证](https://jb.gg/OpenSourceSupport)支持OpFlow开发。CLion是优秀的跨平台C/C++ IDE，强烈推荐用于OpFlow开发。

<img src="https://resources.jetbrains.com/storage/products/company/brand/logos/jb_beam.png" alt="JetBrains Logo (Main) logo." height="192px">
