# ----------------------------------------------------------------------------
#
# Copyright (c) 2019 - 2021 by the OpFlow developers
#
# This file is part of OpFlow.
#
# OpFlow is free software and is distributed under the MPL v2.0 license.
# The full text of the license can be found in the file LICENSE at the top
# level directory of OpFlow.
#
# ----------------------------------------------------------------------------

project(OpFlow_DataStructure_Benchmarks)

if (OPFLOW_WITH_OPENMP)
    add_bench(StencilPad StencilPad.cpp)
endif ()

add_bench(ArrayType ArrayType.cpp)