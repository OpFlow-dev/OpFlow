#include <OpFlow>

#include <iostream>
#include <string_view>

int main(int argc, char* argv[]) {
    if (argc != 2 || (std::string_view(argv[1]) != "1" && std::string_view(argv[1]) != "2")) {
        std::cerr << "Usage: opflow_smoke <expected workers: 1 or 2>\n";
        return 1;
    }
    const int expected_workers = argv[1][0] - '0';

    OpFlow::InitEnvironment(&argc, &argv);
    const int worker = OpFlow::getWorkerId();
    const int workers = OpFlow::getWorkerCount();
    bool passed = workers == expected_workers && worker >= 0 && worker < workers;

#ifdef OPFLOW_WITH_MPI
    int rank = -1;
    int ranks = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &ranks);
    const int contribution = rank + 1;
    int sum = 0;
    const int result = MPI_Allreduce(&contribution, &sum, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);
    passed = passed && worker == rank && workers == ranks && result == MPI_SUCCESS
             && sum == expected_workers * (expected_workers + 1) / 2;
#endif

    if (!passed) {
        std::cerr << "OpFlow consumer failed on worker " << worker << ": expected " << expected_workers
                  << " workers, observed " << workers << '\n';
    } else if (worker == 0) {
        std::cout << "OpFlow " << OpFlow::getVersionStr() << " consumer passed with " << workers
                  << " worker(s)\n";
    }
    OpFlow::FinalizeEnvironment();
    return passed ? 0 : 1;
}
