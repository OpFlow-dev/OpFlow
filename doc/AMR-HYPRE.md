# AMR solves and HYPRE FAC

OpFlow's `CartAMRField` equation handler requires HYPRE SStruct FAC for both composite-grid assembly and the solve. The packaged HYPRE 3.0.0 has no FAC API. With that package, a default AMR `Solve` call fails at compile time with a capability diagnostic. The PCG fallback is not implemented. Structured-grid solvers use a separate handler.

The AMR examples are enabled only when CMake detects FAC. Their Poisson case explicitly selects FAC, and the handler uses FAC operations to clear covered coarse cells and connect refinement levels. Removing the example guard or selecting PCG does not replace those operations.

`AMRNoFACDiagnostic` compiles a two-level AMR Poisson call and checks that the compiler reports the missing capability. Run it after configuring with `OPFLOW_BUILD_TESTS=ON`, `OPFLOW_ENABLE_MODULE=OFF`, and a HYPRE build without FAC:

```sh
ctest --test-dir build -R '^AMRNoFACDiagnostic$' --output-on-failure
```

This test checks the diagnostic, not numerical AMR support. A numerical fallback remains tracked in [issue #99](https://github.com/OpFlow-dev/OpFlow/issues/99). FAC-enabled builds retain their existing solver path. A source build of upstream HYPRE 2.33.0 exposes FAC, but current OpFlow needs additional API and compile fixes before that version can be evaluated as a supported replacement.
