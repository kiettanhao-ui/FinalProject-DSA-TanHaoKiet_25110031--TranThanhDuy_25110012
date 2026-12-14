
#include <iostream>
#include <cstdint>
#include <chrono>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;
using namespace std::chrono;

using ull = uint64_t;

void solveBitmask(int row, ull ld, ull rd, ull colmask,
                  int n, long long& solutions,
                  unsigned long long& nodes) {

    nodes++;

    ull all_ones = (1ULL << n) - 1;

    if (colmask == all_ones) {
        solutions++;
        return;
    }

    ull available = ~(colmask | ld | rd) & all_ones;

    while (available) {
        ull bit = available & -available;
        available -= bit;

        solveBitmask(
            row + 1,
            (ld | bit) << 1,
            (rd | bit) >> 1,
            colmask | bit,
            n,
            solutions,
            nodes
        );
    }
}

int main() {

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> test_sizes = {19};

    ofstream outFile("../results/benchmark_large_19.csv");

    if (!outFile.is_open()) {
        cerr << "Cannot create CSV file!";
        return 1;
    }
    outFile.flush();
    outFile << "N,solutions,nodes_bitmask,time_bitmask\n";

    cout << "LARGE N-QUEENS BITMASK BENCHMARK\n";
    cout << "========================================\n";

    for (int n : test_sizes) {

        cout << "\nRunning N = " << n << " ...\n";

        long long solutions = 0;
        unsigned long long nodes = 0;

        auto start = high_resolution_clock::now();

        solveBitmask(
            0, 0, 0, 0,
            n, solutions, nodes
        );

        auto finish = high_resolution_clock::now();

        double elapsed =
            duration<double>(finish - start).count();

        cout << "Solutions : " << solutions << "\n";
        cout << "Nodes     : " << nodes << "\n";
        cout << "Time      : " << fixed
             << setprecision(4) << elapsed << " seconds\n";

        outFile << n << ","
                << solutions << ","
                << nodes << ","
                << setprecision(10) << elapsed
                << "\n";
    }

    outFile.close();

    cout << "\nCSV exported successfully!\n";

    return 0;
}
