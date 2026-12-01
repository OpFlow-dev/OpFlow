# AMR solves and HYPRE FAC

OpFlow's Conda recipe selects HYPRE 2.33.0 from `opflow-dev`, with the MPI and OpenMP variant matching OpFlow. This package uses the HYPRE release previously bundled with OpFlow and provides the original SStruct FAC entry points. The installed OpFlow smoke test links the FAC creation entry point and checks the HYPRE runtime version.

OpFlow's `CartAMRField` equation handler uses FAC operations to clear covered coarse cells and connect refinement levels. CMake detects FAC before enabling the AMR examples. A source build against a HYPRE version without FAC, such as 3.0.0, reports a compile-time diagnostic for AMR `Solve`. The structured-grid solver remains available with either version.

`AMRNoFACDiagnostic` compiles a two-level AMR Poisson call and checks that the compiler reports the missing capability. Run it after configuring with `OPFLOW_BUILD_TESTS=ON`, `OPFLOW_ENABLE_MODULE=OFF`, and a HYPRE build without FAC:

```sh
ctest --test-dir build -R '^AMRNoFACDiagnostic$' --output-on-failure
```

The Conda migration retains the existing FAC solver path. Coarse/fine operator consistency is tracked in [issue #119](https://github.com/OpFlow-dev/OpFlow/issues/119).
