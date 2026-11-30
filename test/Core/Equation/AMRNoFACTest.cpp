#include <OpFlow>

using namespace OpFlow;

#if AMR_CALL_FORM == 2 || AMR_CALL_FORM == 3
SemiStructSolverParams<SemiStructSolverType::PCG>& unimplementedPCGParams();
#endif

int main(int argc, char** argv) {
    EnvironmentGardian environment(&argc, &argv);
    using Mesh = CartesianAMRMesh<Meta::int_<2>>;
    using Field = CartAMRField<Real, Mesh>;
    auto mesh
            = CartesianAMRMeshDirectComposer<Meta::int_<2>>()
                      .setBaseMesh(MeshBuilder<CartesianMesh<Meta::int_<2>>>()
                                           .newMesh(17, 17)
                                           .setMeshOfDim(0, 0., 1.)
                                           .setMeshOfDim(1, 0., 1.)
                                           .build())
                      .setBuffWidth(1)
                      .setRefinementRatio(2)
                      .addPatch(DS::LevelRange<2>(1, 0, DS::Range<2>(std::array {8, 8}, std::array {25, 25})))
                      .build();
    auto u = ExprBuilder<Field>()
                     .setMesh(mesh)
                     .setName("u")
                     .setLoc({LocOnMesh::Center, LocOnMesh::Center})
                     .setBC(0, DimPos::start, BCType::Dirc, 0.)
                     .setBC(0, DimPos::end, BCType::Dirc, 0.)
                     .setBC(1, DimPos::start, BCType::Dirc, 0.)
                     .setBC(1, DimPos::end, BCType::Dirc, 0.)
                     .build();
    u = 0.;
    auto equation
            = [](auto&& e) { return -d2x<D2SecondOrderCentered>(e) - d2y<D2SecondOrderCentered>(e) == 1.; };
#if AMR_CALL_FORM == 0
    Solve(equation, u);
#elif AMR_CALL_FORM == 1
    Solve<SemiStructSolverType::PCG>(equation, u);
#elif AMR_CALL_FORM == 2
    Solve<SemiStructSolverType::PCG>(equation, u, unimplementedPCGParams());
#elif AMR_CALL_FORM == 3
    Solve<SemiStructSolverType::PCG>(equation, u, unimplementedPCGParams(),
                                     SemiStructSolverParams<SemiStructSolverType::None> {});
#elif AMR_CALL_FORM == 4
    Solve(equation, u, SemiStructSolverParams<SemiStructSolverType::None> {});
#elif AMR_CALL_FORM == 5
    Solve(equation, u, SemiStructSolverParams<SemiStructSolverType::None> {},
          SemiStructSolverParams<SemiStructSolverType::None> {});
#endif
}
