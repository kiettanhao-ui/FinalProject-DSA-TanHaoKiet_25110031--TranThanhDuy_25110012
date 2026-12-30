// Requirement 5: N-Queens bitmask solver mapped onto a simplified VLSI macro placement.
// Build: g++ -std=c++17 -O2 vlsi_placement.cpp -o vlsi      Run: ./vlsi
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <utility>
#include <vector>
using namespace std;
using Net = vector<int>;                       // block ids (block i sits in row i)

struct Problem {
    string name;
    int n;
    vector<pair<int,int>> blocked;             // forbidden sites (row, col)
    vector<Net> nets;
};
struct Result {
    unsigned long long nodes = 0, solutions = 0;
    long long best = -1;                       // -1: no legal placement
    vector<int> bestCol;
    double ms = 0;
};

long long hpwl(const vector<Net>& nets, const vector<int>& col, int placed) {
    long long total = 0;
    for (const Net& net : nets) {
        int r0 = 1000, r1 = -1, c0 = 1000, c1 = -1;
        for (int b : net) if (b < placed) {    // only blocks already placed
            r0 = min(r0, b);      r1 = max(r1, b);
            c0 = min(c0, col[b]); c1 = max(c1, col[b]);
        }
        if (r1 >= 0) total += (r1 - r0) + (c1 - c0);
    }
    return total;
}

// Lower bound: the row span of every net is already known (block i is in row i);
// the column span of the blocks placed so far can only grow.
long long lowerBound(const vector<Net>& nets, const vector<int>& col, int placed) {
    long long total = 0;
    for (const Net& net : nets) {
        int r0 = 1000, r1 = -1, c0 = 1000, c1 = -1;
        for (int b : net) {
            r0 = min(r0, b); r1 = max(r1, b);
            if (b < placed) { c0 = min(c0, col[b]); c1 = max(c1, col[b]); }
        }
        if (r1 >= 0) total += r1 - r0;
        if (c1 >= 0) total += c1 - c0;
    }
    return total;
}

struct Solver {
    const Problem& p; bool bound; Result res;
    vector<uint32_t> allowed; vector<int> col; uint32_t all;
    Solver(const Problem& q, bool useBound) : p(q), bound(useBound), col(q.n) {
        all = (1u << p.n) - 1;
        allowed.assign(p.n, all);
        for (auto [r, c] : p.blocked) allowed[r] &= ~(1u << c);
    }
    void dfs(int row, uint32_t cm, uint32_t ld, uint32_t rd) {
        ++res.nodes;
        if (bound && res.best >= 0 && lowerBound(p.nets, col, row) >= res.best) return;
        if (row == p.n) {
            ++res.solutions;
            long long w = hpwl(p.nets, col, p.n);
            if (res.best < 0 || w < res.best) { res.best = w; res.bestCol = col; }
            return;
        }
        uint32_t avail = ~(cm | ld | rd) & all & allowed[row];
        while (avail) {
            uint32_t bit = avail & -avail;
            avail ^= bit;
            col[row] = __builtin_ctz(bit);
            dfs(row + 1, cm | bit, (ld | bit) << 1, (rd | bit) >> 1);
        }
    }
    Result run() {
        auto t = chrono::steady_clock::now();
        dfs(0, 0, 0, 0);
        res.ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t).count();
        return res;
    }
};

// Independent check: try every column permutation, no bitmask, no pruning.
Result bruteForce(const Problem& p) {
    Result r; vector<int> c(p.n); iota(c.begin(), c.end(), 0);
    do {
        bool ok = true;
        for (auto [br, bc] : p.blocked) if (c[br] == bc) ok = false;
        for (int i = 0; ok && i < p.n; ++i)
            for (int j = i + 1; j < p.n; ++j)
                if (abs(c[i] - c[j]) == j - i) { ok = false; break; }
        if (!ok) continue;
        ++r.solutions;
        long long w = hpwl(p.nets, c, p.n);
        if (r.best < 0 || w < r.best) { r.best = w; r.bestCol = c; }
    } while (next_permutation(c.begin(), c.end()));
    return r;
}

string cols(const vector<int>& v) {
    string s;
    for (int x : v) s += (s.empty() ? "" : " ") + to_string(x);
    return s.empty() ? "-" : s;
}
vector<Net> chainNets(int n) {                 // deterministic synthetic netlist
    vector<Net> v;
    for (int i = 0; i + 1 < n; ++i) v.push_back({i, i + 1});
    if (n >= 4) { v.push_back({0, n - 1}); v.push_back({1, n / 2, n - 2}); }
    return v;
}
vector<pair<int,int>> pattern(int n) {         // same obstacle rule as Requirement 3
    vector<pair<int,int>> v;
    for (int r = 0; r < n; ++r) v.push_back({r, (2 * r + 1) % n});
    return v;
}

// Human-readable record of one test case (grid: Bi = block, X = blocked, . = free).
void writeReport(ostream& out, const Problem& p, const Result& e, const Result& b, const string& check) {
    out << "==== " << p.name << " (N = " << p.n << ") ====\n";
    out << "Blocked sites (row,col):";
    for (auto [r, c] : p.blocked) out << " (" << r << ',' << c << ')';
    if (p.blocked.empty()) out << " none";
    out << "\nNets:";
    for (const Net& net : p.nets) {
        out << " {";
        for (size_t i = 0; i < net.size(); ++i) out << (i ? "," : "") << 'B' << net[i];
        out << '}';
    }
    if (p.nets.empty()) out << " none";
    out << "\nLegal placements: " << e.solutions
        << "\nNodes: exhaustive " << e.nodes << ", branch-and-bound " << b.nodes
        << "\nTime (ms): exhaustive " << e.ms << ", branch-and-bound " << b.ms
        << "\nBrute-force check: " << check << '\n';
    if (e.best < 0) { out << "Result: NO LEGAL PLACEMENT\n\n"; return; }
    out << "Best HPWL: " << e.best << "\nBest columns (B0..): " << cols(e.bestCol) << '\n';
    vector<string> grid(p.n, string(p.n, '.'));
    for (auto [r, c] : p.blocked) grid[r][c] = 'X';
    for (int r = 0; r < p.n; ++r) {
        for (int c = 0; c < p.n; ++c) {
            string cell = e.bestCol[r] == c ? "B" + to_string(r) : string(1, grid[r][c]);
            cell.resize(4, ' ');
            out << cell;
        }
        out << '\n';
    }
    out << '\n';
}

int main() {
    vector<Net> demo = {{0, 4}, {1, 3}, {0, 2, 3}};
    vector<Problem> tests = {
        {"MINIMUM-VLSI-4", 4, {},
            {{0,1}, {1,2}, {2,3}, {0,3}}},
        {"HAND-5", 5, {{0,0},{2,2}}, demo},
        {"EDGE-n1", 1, {}, {}},
        {"EDGE-n2", 2, {}, {{0,1}}},
        {"EDGE-n3", 3, {}, {{0,2}}},
        {"EDGE-n1-blocked", 1, {{0,0}}, {}},
        {"EDGE-row-blocked", 5, {{2,0},{2,1},{2,2},{2,3},{2,4}}, demo},
        {"EDGE-last-row-blocked", 8, {{7,0},{7,1},{7,2},{7,3},{7,4},{7,5},{7,6},{7,7}}, chainNets(8)},
        {"EDGE-no-nets", 6, {}, {}},
        {"EDGE-duplicate-nets", 6, {}, {{0,5},{0,5},{0,5}}},
    };
    for (int n : {8, 10, 12, 13, 14})
        tests.push_back({"LARGE-" + to_string(n), n, pattern(n), chainNets(n)});

    string dir = "../results/";
    ofstream csv(dir + "requirement5_vlsi_results.csv");
    if (!csv) { dir = ""; csv.clear(); csv.open("requirement5_vlsi_results.csv"); }
    ofstream report(dir + "requirement5_vlsi_report.txt");
    if (!csv || !report) { cerr << "Cannot open output files\n"; return 1; }
    csv << "case,N,solutions,nodes_exhaustive,time_ms_exhaustive,nodes_bnb,time_ms_bnb,best_hpwl,best_cols,brute_check\n";
    bool allOk = true;
    for (const Problem& p : tests) {
        Result e = Solver(p, false).run(), b = Solver(p, true).run();
        string check = "not_run";
        bool ok = e.best == b.best;
        if (p.n <= 10) {
            Result f = bruteForce(p);
            ok = ok && f.best == e.best && f.solutions == e.solutions;
            check = ok ? "PASS" : "FAIL";
        }
        allOk = allOk && ok;
        csv << p.name << ',' << p.n << ',' << e.solutions << ',' << e.nodes << ',' << e.ms << ','
            << b.nodes << ',' << b.ms << ',' << e.best << ',' << cols(e.bestCol) << ',' << check << '\n';
        writeReport(report, p, e, b, check);
        cout << p.name << ": solutions=" << e.solutions << " nodes=" << e.nodes << "/" << b.nodes
             << " best=" << e.best << " cols=[" << cols(e.bestCol) << "] " << check << '\n';
    }
    report << (allOk ? "ALL CHECKS PASSED\n" : "CHECK FAILED\n");
    cout << "Saved: " << dir << "requirement5_vlsi_report.txt and requirement5_vlsi_results.csv\n";
    cout << (allOk ? "ALL CHECKS PASSED\n" : "CHECK FAILED\n");
    return allOk ? 0 : 1;
}