
#include <iostream>
#include <vector>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <chrono>

using namespace std;

// Bitmask N-Queens with obstacles
void solveBitmask(
    int row,
    uint64_t ld,
    uint64_t rd,
    uint64_t colmask,
    int n,
    uint64_t all_ones,
    const vector<uint64_t>& allowed,
    unsigned long long& solutions,
    unsigned long long& nodes
) {
    nodes++;

    // All rows have been assigned a queen
    if (row == n) {
        solutions++;
        return;
    }

    // Find positions not attacked by other queens
    uint64_t available =
        ~(colmask | ld | rd) & all_ones;

    // Remove blocked positions
    available &= allowed[row];

    while (available) {
        // Extract the lowest available bit
        uint64_t bit = available & -available;

        // Remove this bit from available positions
        available ^= bit;

        solveBitmask(
            row + 1,
            (ld | bit) << 1,
            (rd | bit) >> 1,
            colmask | bit,
            n,
            all_ones,
            allowed,
            solutions,
            nodes
        );
    }
}

// Create allowed positions for a normal board
vector<uint64_t> createNormalBoard(int n, uint64_t all_ones) {
    return vector<uint64_t>(n, all_ones);
}

// Create allowed positions for a board with obstacles
vector<uint64_t> createObstacleBoard(int n, uint64_t all_ones) {
    vector<uint64_t> allowed(n, all_ones);

    for (int row = 0; row < n; row++) {
        int blockedCol = (2 * row + 1) % n;

        // Set the blocked position to 0
        allowed[row] &= ~(1ULL << blockedCol);
    }

    return allowed;
}

// Run one experiment
void runExperiment(
    int n,
    const vector<uint64_t>& allowed,
    uint64_t all_ones,
    unsigned long long& solutions,
    unsigned long long& nodes,
    double& elapsed
) {
    solutions = 0;
    nodes = 0;

    auto start = chrono::high_resolution_clock::now();

    solveBitmask(
        0, 0, 0, 0,
        n,
        all_ones,
        allowed,
        solutions,
        nodes
    );

    auto end = chrono::high_resolution_clock::now();

    elapsed = chrono::duration<double>(end - start).count();
}

int main() {
    vector<int> test_sizes = {8, 10, 12, 14};

    ofstream outFile("../results/requirement3_results.csv");

    if (!outFile.is_open()) {
        cerr << "Cannot open output CSV file!\n";
        return 1;
    }

    outFile << "N,BoardType,Solutions,Nodes,Time\n";

    cout << "N-QUEENS OBSTACLE BENCHMARK\n";
    cout << "========================================\n";

    for (int n : test_sizes) {
        uint64_t all_ones = (1ULL << n) - 1;

        // Normal board
        vector<uint64_t> normalBoard =
            createNormalBoard(n, all_ones);

        unsigned long long normalSolutions, normalNodes;
        double normalTime;

        runExperiment(
            n, normalBoard, all_ones,
            normalSolutions, normalNodes, normalTime
        );

        // Board with obstacles
        vector<uint64_t> obstacleBoard =
            createObstacleBoard(n, all_ones);

        unsigned long long obstacleSolutions, obstacleNodes;
        double obstacleTime;

        runExperiment(
            n, obstacleBoard, all_ones,
            obstacleSolutions, obstacleNodes, obstacleTime
        );

        cout << "\nN = " << n << "\n";

        cout << "Normal Board:\n";
        cout << "Solutions: " << normalSolutions << "\n";
        cout << "Nodes: " << normalNodes << "\n";
        cout << "Time: " << normalTime << " seconds\n";

        cout << "\nObstacle Board:\n";
        cout << "Solutions: " << obstacleSolutions << "\n";
        cout << "Nodes: " << obstacleNodes << "\n";
        cout << "Time: " << obstacleTime << " seconds\n";

        // Export normal board results
        outFile << n << ",Normal,"
                << normalSolutions << ","
                << normalNodes << ","
                << normalTime << "\n";

        // Export obstacle board results
        outFile << n << ",Obstacles,"
                << obstacleSolutions << ","
                << obstacleNodes << ","
                << obstacleTime << "\n";
    }

    outFile.close();

    cout << "\nResults exported successfully!\n";

    return 0;
}
