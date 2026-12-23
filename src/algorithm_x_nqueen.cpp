#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <chrono>
#include <algorithm>
using namespace std;
class AlgorithmX {
private:
    int n;
    int totalColumns;

    // Each candidate represents one queen position
    vector<vector<int>> rowColumns;

    // Store candidate rows for each constraint
    vector<vector<int>> columnRows;

    // Track active rows and columns
    vector<bool> activeRows;
    vector<bool> activeColumns;

    unsigned long long solutions = 0;
    unsigned long long nodes = 0;

    // Build Exact Cover matrix for normal N-Queens
    void buildMatrix() {

        // 2n primary + 4n-2 secondary constraints
        totalColumns = 6 * n - 2;

        columnRows.resize(totalColumns);

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {

                vector<int> constraints;

                // Primary constraints
                int rowConstraint = r;
                int colConstraint = n + c;

                // Secondary constraints
                int diag1 = 2 * n + (r - c + n - 1);
                int diag2 = 4 * n - 1 + (r + c);

                constraints.push_back(rowConstraint);
                constraints.push_back(colConstraint);
                constraints.push_back(diag1);
                constraints.push_back(diag2);

                int rowID = rowColumns.size();

                rowColumns.push_back(constraints);

                for (int col : constraints) {
                    columnRows[col].push_back(rowID);
                }
            }
        }

        activeRows.assign(rowColumns.size(), true);
        activeColumns.assign(totalColumns, true);
    }

    // Algorithm X recursive search
    void search() {

        nodes++;

        int selectedColumn = -1;
        int minCount = 1000000000;

        // Select primary column with minimum candidates
        for (int col = 0; col < 2 * n; col++) {

            if (!activeColumns[col])
                continue;

            int count = 0;

            for (int row : columnRows[col]) {
                if (activeRows[row])
                    count++;
            }

            if (count < minCount) {
                minCount = count;
                selectedColumn = col;
            }
        }

        // All primary constraints are satisfied
        if (selectedColumn == -1) {
            solutions++;
            return;
        }

        // No candidate can satisfy this constraint
        if (minCount == 0)
            return;

        // Try every candidate row
        for (int row : columnRows[selectedColumn]) {

            if (!activeRows[row])
                continue;

            vector<int> changedRows;
            vector<int> changedColumns;

            // Cover all constraints of the selected row
            for (int col : rowColumns[row]) {

                if (!activeColumns[col])
                    continue;

                activeColumns[col] = false;
                changedColumns.push_back(col);

                // Remove conflicting candidate rows
                for (int conflictRow : columnRows[col]) {

                    if (activeRows[conflictRow]) {
                        activeRows[conflictRow] = false;
                        changedRows.push_back(conflictRow);
                    }
                }
            }

            // Continue searching
            search();

            // Restore rows
            for (int r : changedRows) {
                activeRows[r] = true;
            }

            // Restore columns
            for (int c : changedColumns) {
                activeColumns[c] = true;
            }
        }
    }

public:
    AlgorithmX(int size) {
        n = size;
        buildMatrix();
    }

    void solve(
        unsigned long long& resultSolutions,
        unsigned long long& resultNodes,
        double& elapsed
    ) {
        solutions = 0;
        nodes = 0;

        auto start = chrono::high_resolution_clock::now();

        search();

        auto end = chrono::high_resolution_clock::now();

        elapsed = chrono::duration<double>(
            end - start
        ).count();

        resultSolutions = solutions;
        resultNodes = nodes;
    }
};

// Run one experiment
void runExperiment(
    int n,
    ofstream& outFile
) {
    AlgorithmX solver(n);

    unsigned long long solutions;
    unsigned long long nodes;
    double elapsed;

    solver.solve(solutions, nodes, elapsed);

    cout << "\nN = " << n << "\n";

    cout << "Solutions: " << solutions << "\n";
    cout << "Nodes: " << nodes << "\n";

    cout << fixed << setprecision(8);
    cout << "Time: " << elapsed << " seconds\n";

    // Export results
    outFile << n << ","
            << "AlgorithmX,"
            << solutions << ","
            << nodes << ","
            << setprecision(10)
            << elapsed << "\n";
}

int main() {

    // Test sizes
    vector<int> testSizes = {8, 10, 12, 14, 15, 16, 17};

    ofstream outFile(
    "../results/requirement4_algorithm_x_results.csv"
    );

    if (!outFile.is_open()) {
    cerr << "Cannot open output CSV file!\n";
    return 1;
    }

    outFile << "N,Algorithm,Solutions,Nodes,Time\n";

    cout << "========================================\n";
    cout << "       N-QUEENS ALGORITHM X BENCHMARK\n";
    cout << "========================================\n";

    for (int n : testSizes) {

        runExperiment(n, outFile);
    }

    outFile.close();

    cout << "\n========================================\n";
    cout << "Results exported successfully!\n";
    cout << "========================================\n";

    return 0;
}
