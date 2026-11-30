Installation
++++++++++++

OpFlow is a header-only C++26 library with compiled solver and I/O dependencies.
Use CMake 4.0.2 or newer and a C++26 compiler with a matching standard library.
The migration audit built with Clang 21 on macOS and GCC 16 on Linux.
Linux and macOS are supported. On Windows, use WSL.

Install a Conda package
-----------------------

.. important::

    The public ``opflow-dev`` OpFlow packages still have known migration defects.
    The commands in this section require a corrected release that has passed
    the installed-consumer checks. Publication is a separate release step.
    Until that release is available, use the source-build instructions below
    with validated dependencies or locally rebuilt packages.

Create an environment with the ``opflow-dev`` and ``conda-forge`` channels.
Keep the compiler, MPI implementation, and dependencies in the same environment.
The commands below use Linux x86_64 compiler packages. On Apple Silicon, replace
``gcc_linux-64 gxx_linux-64`` with ``clang_osx-arm64 clangxx_osx-arm64`` in both commands.
Activate the environment after installation to set ``CC`` and ``CXX`` to the Conda compilers.
For a build without MPI or OpenMP, run:

.. code-block:: bash

    conda create -n opflow --override-channels -c opflow-dev -c conda-forge \
        'opflow=*=mpi_nompi_openmp_off_*' 'cmake>=4.0.2' ninja gcc_linux-64 gxx_linux-64
    conda activate opflow

For Open MPI with OpenMP, create a separate environment:

.. code-block:: bash

    conda create -n opflow-mpi --override-channels -c opflow-dev -c conda-forge \
        'opflow=*=mpi_openmpi_openmp_on_*' 'cmake>=4.0.2' ninja gcc_linux-64 gxx_linux-64
    conda activate opflow-mpi

The recipe supports ``nompi`` and ``openmpi``, each with ``openmp_on`` or
``openmp_off``. Replace the corresponding build-string component to select
another combination. ``nompi`` disables MPI only. It does not disable I/O.
HDF5 and VTK are always enabled. The package selects serial TecIO and serial
HDF5 for ``nompi``, or TecIO-MPI and matching parallel HDF5 for Open MPI.

Use the installed CMake target
------------------------------

Create a ``CMakeLists.txt`` next to your application's ``main.cpp``:

.. code-block:: cmake

    cmake_minimum_required(VERSION 4.0.2)
    project(my_opflow_app LANGUAGES C CXX)
    set(CMAKE_CXX_STANDARD 26)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
    find_package(opflow CONFIG REQUIRED)
    add_executable(my_opflow_app main.cpp)
    target_link_libraries(my_opflow_app PRIVATE opflow::opflow)

When selecting a macOS deployment target on Apple Silicon, use
``-DCMAKE_OSX_DEPLOYMENT_TARGET=13.3`` or a newer target.
The Conda libc++ floating-point ``std::to_chars`` implementation requires macOS
13.3. A native build's default deployment target may already meet this requirement.
Set the deployment target before ``project()`` if you set it in CMake code.

Enable C because dependency discovery includes the HDF5 C library.
Disable module scanning for the header-only build.
With the Conda environment active, configure and build your application:

.. code-block:: bash

    cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="$CONDA_PREFIX" \
        -DCMAKE_C_COMPILER="${CC:?Activate the Conda compiler environment}" \
        -DCMAKE_CXX_COMPILER="${CXX:?Activate the Conda compiler environment}"
    cmake --build build

For Open MPI, replace the compiler arguments with
``-DCMAKE_C_COMPILER="$CONDA_PREFIX/bin/mpicc"`` and
``-DCMAKE_CXX_COMPILER="$CONDA_PREFIX/bin/mpicxx"``.
The installed package records its MPI and OpenMP settings.
To change those settings, install another package variant in a separate environment.

Build and install from source
------------------------------

The source build uses dependencies from the active Conda environment.
It does not download or build vendored dependencies.
Install a C++26 toolchain and all required dependencies before configuration.
The commands below use Linux x86_64 compiler packages. On Apple Silicon, replace
``gcc_linux-64 gxx_linux-64`` with ``clang_osx-arm64 clangxx_osx-arm64`` in both
source dependency commands. Activate the environment after installation so
``CC`` and ``CXX`` select the Conda compilers.
For a source build without MPI or OpenMP, run:

.. code-block:: bash

    conda create -n opflow-src --override-channels -c opflow-dev -c conda-forge \
        'cmake>=4.0.2' ninja gcc_linux-64 gxx_linux-64 spdlog tbb-devel amgcl vtk \
        'hypre=*=mpi_nompi_openmp_off_*' tecio 'hdf5=*=nompi*' 'mpi=*=mpi_serial'
    conda activate opflow-src
    git clone https://github.com/OpFlow-dev/OpFlow.git
    cd OpFlow
    cmake -S . -B build -G Ninja \
        -DCMAKE_PREFIX_PATH="$CONDA_PREFIX" \
        -DCMAKE_C_COMPILER="${CC:?Activate the Conda compiler environment}" \
        -DCMAKE_CXX_COMPILER="${CXX:?Activate the Conda compiler environment}" \
        -DCMAKE_INSTALL_PREFIX="$CONDA_PREFIX" \
        -DOPFLOW_WITH_MPI=OFF -DOPFLOW_WITH_OPENMP=OFF \
        -DOPFLOW_ENABLE_MODULE=OFF -DOPFLOW_INSTALL=ON
    cmake --build build
    cmake --install build

This installs the headers and CMake package into the active environment.
Use ``find_package(opflow CONFIG REQUIRED)`` as shown above to build a consumer.
Keep the source installation and its dependencies in the same environment.

To build with Open MPI and OpenMP, create the matching dependency environment:

.. code-block:: bash

    conda create -n opflow-src-mpi --override-channels -c opflow-dev -c conda-forge \
        'cmake>=4.0.2' ninja gcc_linux-64 gxx_linux-64 spdlog tbb-devel amgcl vtk openmpi \
        'hypre=*=mpi_openmpi_openmp_on_*' tecio-mpi 'hdf5=*=mpi_openmpi*'
    conda activate opflow-src-mpi

On macOS, also install ``llvm-openmp`` into this environment.
From the OpFlow checkout, configure a separate build directory:

.. code-block:: bash

    cmake -S . -B build-mpi -G Ninja \
        -DCMAKE_PREFIX_PATH="$CONDA_PREFIX" \
        -DCMAKE_C_COMPILER="$CONDA_PREFIX/bin/mpicc" \
        -DCMAKE_CXX_COMPILER="$CONDA_PREFIX/bin/mpicxx" \
        -DMPI_C_COMPILER="$CONDA_PREFIX/bin/mpicc" \
        -DMPI_CXX_COMPILER="$CONDA_PREFIX/bin/mpicxx" \
        -DCMAKE_INSTALL_PREFIX="$CONDA_PREFIX" \
        -DOPFLOW_WITH_MPI=ON -DOPFLOW_WITH_OPENMP=ON \
        -DOPFLOW_ENABLE_MODULE=OFF -DOPFLOW_INSTALL=ON
    cmake --build build-mpi
    cmake --install build-mpi

Match the HYPRE MPI and OpenMP variant to the OpFlow configuration.
Use serial TecIO for ``OPFLOW_WITH_MPI=OFF`` and TecIO-MPI for
``OPFLOW_WITH_MPI=ON``. Do not mix MPI implementations in one environment.

.. note::

    On macOS, use a native SDK compatible with the Conda compiler and libc++.
    The migration audit reproduced undefined ``NAN`` and ``INFINITY`` errors
    with the older default SDK. The same source tests passed with the installed
    macOS 26.5 SDK. If you encounter these errors, select a compatible installed
    SDK with ``-DCMAKE_OSX_SYSROOT=/path/to/MacOSX.sdk`` in a fresh build directory.
    Use your installed SDK path rather than copying the audit machine's path.

Build examples and tests
------------------------

Add ``-DOPFLOW_BUILD_EXAMPLES=ON`` to the source configuration, then build and
run the one-dimensional convection example:

.. code-block:: bash

    cmake --build build --target CONV1D
    ./build/examples/CONV1D/CONV1D

For tests, install ``gtest`` in the dependency environment and configure with
``-DOPFLOW_BUILD_TESTS=ON``. Build and run the suite:

.. code-block:: bash

    cmake --build build --target AllTests
    ctest --test-dir build --output-on-failure

For benchmarks, install ``benchmark`` and enable ``OPFLOW_BUILD_BENCHMARKS``.
To build documentation, install Doxygen 1.9.2 or newer, Sphinx,
``sphinx-rtd-dark-mode``, Breathe, and GitPython, then enable ``OPFLOW_BUILD_DOCS``.
Build the documentation with ``cmake --build build --target doc``.

Configuration defaults
----------------------

The source build uses ``Release`` mode by default. Tests, examples, benchmarks,
documentation, and C++ modules are disabled by default.
``OPFLOW_WITH_MPI`` defaults to ``OFF`` and ``OPFLOW_WITH_OPENMP`` defaults to
``ON``. Set both explicitly to match the dependency variants.
``OPFLOW_WITH_HDF5`` and ``OPFLOW_WITH_VTK`` are forced ``ON``.
The removed ``OPFLOW_*_EXTERNAL`` and pre-download options no longer select dependencies.

Maintainer recipes
------------------

Maintain the AMGCL, HYPRE, and TecIO dependency recipes in
`OpFlow-dev/third-party <https://github.com/OpFlow-dev/third-party>`_.
The OpFlow package recipe is in ``conda/recipe`` in this repository.
Its ``conda_build_config.yaml`` defines the MPI and OpenMP variants.

To build a local OpFlow package, install ``conda-build`` and run from the checkout:

.. code-block:: bash

    conda build conda/recipe --no-anaconda-upload \
        --override-channels -c opflow-dev -c conda-forge \
        --variants '{"mpi": "nompi", "openmp": "off"}'

This builds and tests a local package. It does not publish a release.
If dependency fixes are not published, build the corresponding recipes from
``third-party`` first. Add their local channel before ``opflow-dev`` in the
source dependency installation commands above.
For local OpFlow package validation, also adjust the ``opflow-dev::`` dependency
requirements in a temporary recipe copy to use that local channel.
Adding a channel alone does not override a channel-qualified requirement.
Validate the installed consumer before publishing corrected packages.
