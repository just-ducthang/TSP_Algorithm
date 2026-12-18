#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

// Tai su dung truc tiep cau truc va cac ham giai thuat trong main.cpp (khong sua file goc)
#define main tsp_original_main
#include "main.cpp"
#undef main

struct BenchSpec {
    string type;
    int idx;
};

struct RawRow {
    string file;
    int n;
    string type;
    int run;
    string algo;
    string status;
    bool hasCost;
    double cost;
    bool hasGap;
    double gapPct;
    bool hasTime;
    double timeMs;
    bool hasOps;
    long long ops;
    string check;

    RawRow()
        : n(0), run(0), hasCost(false), cost(0.0),
          hasGap(false), gapPct(0.0), hasTime(false), timeMs(0.0),
          hasOps(false), ops(0) {}
};

// Tao ten file khop voi gen_tests.cpp
string makeBenchFileName(const string& dir, int n, const string& type, int idx) {
    ostringstream oss;
    oss << dir << "/n" << setw(3) << setfill('0') << n
        << "_" << type << "_" << setw(2) << setfill('0') << idx << ".txt";
    return oss.str();
}

string makeShortName(int n, const string& type, int idx) {
    ostringstream oss;
    oss << "n" << setw(3) << setfill('0') << n
        << "_" << type << "_" << setw(2) << setfill('0') << idx << ".txt";
    return oss.str();
}

// Kiem tra tinh hop le cua chu trinh va doi chieu lai tong chi phi
bool verifyTour(int n, const vector<vector<double>>& dist, const vector<int>& path, double reportedCost) {
    if (static_cast<int>(path.size()) != n + 1) return false;
    if (path.front() != 0 || path.back() != 0) return false;

    vector<bool> seen(n, false);
    double sum = 0.0;
    for (int i = 0; i < n; ++i) {
        int u = path[i];
        int v = path[i + 1];
        if (u < 0 || u >= n || v < 0 || v >= n) return false;
        if (seen[u]) return false;
        seen[u] = true;
        sum += dist[u][v];
    }
    return fabs(sum - reportedCost) <= 1e-6;
}

// Ban sao y het branchAndBoundRec trong main.cpp, them kiem tra timeout moi 16384 nut
// (khong cong them vao basicOps de giu nguyen so phep toan cua main.cpp)
void branchAndBoundRecGuarded(int n,
                              const vector<vector<double>>& dist,
                              const vector<double>& minOut,
                              int level,
                              double currentCost,
                              double currentBound,
                              vector<bool>& visited,
                              vector<int>& currentPath,
                              double& bestCost,
                              vector<int>& bestPath,
                              long long& basicOps,
                              const chrono::high_resolution_clock::time_point& startTime,
                              double timeoutSec,
                              long long& nodeTicks,
                              bool& timedOut) {
    if (((++nodeTicks) & 16383LL) == 0) {
        double elapsed = chrono::duration<double>(
            chrono::high_resolution_clock::now() - startTime).count();
        if (elapsed >= timeoutSec) {
            timedOut = true;
            return;
        }
    }

    if (level == n) {
        double total = currentCost + dist[currentPath[level - 1]][0];
        basicOps += 2;
        if (total < bestCost) {
            bestCost = total;
            bestPath = currentPath;
            bestPath.push_back(0);
        }
        return;
    }

    int u = currentPath[level - 1];
    for (int v = 1; v < n; ++v) {
        basicOps++;
        if (!visited[v]) {
            double nextCost = currentCost + dist[u][v];
            double nextBound = currentBound - minOut[u] + dist[u][v];
            basicOps += 3;

            if (nextBound < bestCost) {
                visited[v] = true;
                currentPath[level] = v;

                branchAndBoundRecGuarded(n, dist, minOut, level + 1, nextCost, nextBound,
                                         visited, currentPath, bestCost, bestPath, basicOps,
                                         startTime, timeoutSec, nodeTicks, timedOut);

                visited[v] = false;
                if (timedOut) {
                    return;
                }
            }
        }
    }
}

TSPResult solveBranchAndBoundGuarded(int n,
                                     const vector<vector<double>>& dist,
                                     double timeoutSec,
                                     bool& timedOut) {
    TSPResult res;
    res.algoName = "Nhanh can (Branch and Bound)";
    res.totalCost = 0.0;
    res.timeMs = 0.0;
    res.basicOps = 0;
    res.skipped = false;
    timedOut = false;

    if (n > 18) {
        res.skipped = true;
        res.note = "Bo qua (N > 18)";
        return res;
    }

    auto start = chrono::high_resolution_clock::now();

    vector<double> minOut(n, numeric_limits<double>::infinity());
    double initialBound = 0.0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            res.basicOps++;
            if (i != j && dist[i][j] < minOut[i]) {
                minOut[i] = dist[i][j];
            }
        }
        initialBound += minOut[i];
    }

    vector<bool> visited(n, false);
    vector<int> currentPath(n, 0);
    visited[0] = true;
    currentPath[0] = 0;

    double bestCost = numeric_limits<double>::infinity();
    vector<int> bestPath;
    long long nodeTicks = 0;

    branchAndBoundRecGuarded(n, dist, minOut, 1, 0.0, initialBound,
                             visited, currentPath, bestCost, bestPath, res.basicOps,
                             start, timeoutSec, nodeTicks, timedOut);

    auto end = chrono::high_resolution_clock::now();
    res.timeMs = chrono::duration<double, milli>(end - start).count();

    if (timedOut) {
        res.note = "Timeout";
        return res;
    }

    res.path = bestPath;
    res.totalCost = bestCost;
    res.note = "Loi giai toi uu chinh xac (co cat tia)";
    return res;
}

pair<double, double> calcMeanStd(const vector<double>& vals) {
    if (vals.empty()) return make_pair(0.0, 0.0);
    double sum = 0.0;
    for (size_t i = 0; i < vals.size(); ++i) sum += vals[i];
    double mean = sum / static_cast<double>(vals.size());
    if (vals.size() < 2) return make_pair(mean, 0.0);
    double sq = 0.0;
    for (size_t i = 0; i < vals.size(); ++i) {
        double d = vals[i] - mean;
        sq += d * d;
    }
    return make_pair(mean, sqrt(sq / static_cast<double>(vals.size() - 1)));
}

bool checkValidationFile(const string& path, double expectedOpt, double timeoutSec) {
    int n = 0;
    vector<vector<double>> dist;
    string err;
    if (!readInputFromFile(path, n, dist, err)) {
        cerr << "[LOI] Khong doc duoc file kiem chung " << path << ": " << err << "\n";
        return false;
    }

    TSPResult bf = solveBruteForce(n, dist);
    TSPResult bb = solveBranchAndBound(n, dist);
    bool timedOut = false;
    TSPResult bbg = solveBranchAndBoundGuarded(n, dist, timeoutSec, timedOut);
    TSPResult gr = solveGreedy(n, dist);

    bool ok = !timedOut
              && verifyTour(n, dist, bf.path, bf.totalCost)
              && verifyTour(n, dist, bb.path, bb.totalCost)
              && verifyTour(n, dist, bbg.path, bbg.totalCost)
              && verifyTour(n, dist, gr.path, gr.totalCost)
              && fabs(bf.totalCost - expectedOpt) <= 1e-6
              && fabs(bb.totalCost - expectedOpt) <= 1e-6
              && fabs(bbg.totalCost - bb.totalCost) <= 1e-6
              && (bbg.path == bb.path)
              && (bbg.basicOps == bb.basicOps)
              && (gr.totalCost + 1e-6 >= expectedOpt);

    cout << (ok ? "[PASS] " : "[FAIL] ") << path
         << " | BF=" << fixed << setprecision(2) << bf.totalCost
         << " | BnB=" << bb.totalCost << " (ops=" << bb.basicOps << ")"
         << " | BnB_guard=" << bbg.totalCost << " (ops=" << bbg.basicOps << ")"
         << " | Greedy=" << gr.totalCost << "\n";
    return ok;
}

int main() {
    const int RUNS = 5;
    const double BNB_TIMEOUT_SEC = 5.0;
    const string BENCH_DIR = "tests/bench";
    const string RAW_CSV = "data/results_raw.csv";
    const string SUMMARY_CSV = "data/results_summary.csv";

    cout << "=== 1. KIEM CHUNG DUNG & DONG BO VOI main.cpp ===\n";
    bool v4 = checkValidationFile("tests/validation/test_dung_4d.txt", 21.0, BNB_TIMEOUT_SEC);
    bool v6 = checkValidationFile("tests/validation/test_dung_6d.txt", 76.0, BNB_TIMEOUT_SEC);
    if (!v4 || !v6) {
        cerr << "[LOI] Kiem chung dau vao that bai. Dung benchmark.\n";
        return 1;
    }

    // 16 muc kich thuoc giong het gen_tests.cpp
    vector<int> sizes = {4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 16, 18, 25, 50, 100, 200};
    vector<BenchSpec> specs;
    specs.push_back(BenchSpec{"random", 1});
    specs.push_back(BenchSpec{"random", 2});
    specs.push_back(BenchSpec{"random", 3});
    specs.push_back(BenchSpec{"best", 1});
    specs.push_back(BenchSpec{"worst", 1});

    vector<RawRow> rawRows;
    map<tuple<string, string, int>, vector<RawRow>> groups;

    int totalFiles = 0;
    int failChecks = 0;
    int timeoutEvents = 0;
    bool bnbWorstTimedOut = false;

    cout << "\n=== 2. CHAY THUC NGHIEM (80 file x " << RUNS << " lan, timeout BnB = "
         << BNB_TIMEOUT_SEC << "s) ===\n";

    for (size_t s = 0; s < sizes.size(); ++s) {
        int n = sizes[s];
        cout << "[n=" << setw(3) << n << "] " << flush;

        for (size_t k = 0; k < specs.size(); ++k) {
            const BenchSpec& sp = specs[k];
            string fullPath = makeBenchFileName(BENCH_DIR, n, sp.type, sp.idx);
            string shortName = makeShortName(n, sp.type, sp.idx);

            int readN = 0;
            vector<vector<double>> dist;
            string err;
            if (!readInputFromFile(fullPath, readN, dist, err) || readN != n) {
                cerr << "\n[LOI] Khong doc duoc file benchmark '" << fullPath << "': " << err << "\n";
                return 1;
            }
            ++totalFiles;

            bool fileBnbTimedOut = false;
            bool fileAnyTimeoutLogged = false;

            for (int r = 1; r <= RUNS; ++r) {
                // 1) Brute Force
                TSPResult bf = solveBruteForce(n, dist);
                // 2) Branch and Bound (co bao ve timeout)
                TSPResult bb;
                string bbStatus = "ok";
                bool bbTimedOutNow = false;
                if (n > 18) {
                    bb.skipped = true;
                    bbStatus = "skipped";
                } else if (sp.type == "worst" && bnbWorstTimedOut) {
                    bb.skipped = true;
                    bbStatus = "timeout_skipped";
                } else if (fileBnbTimedOut) {
                    bb.skipped = true;
                    bbStatus = "timeout_skipped";
                } else {
                    bb = solveBranchAndBoundGuarded(n, dist, BNB_TIMEOUT_SEC, bbTimedOutNow);
                    if (bbTimedOutNow) {
                        bb.skipped = true;
                        bbStatus = "timeout";
                        fileBnbTimedOut = true;
                        fileAnyTimeoutLogged = true;
                        if (sp.type == "worst") {
                            bnbWorstTimedOut = true;
                        }
                    }
                }
                // 3) Greedy
                TSPResult gr = solveGreedy(n, dist);

                bool bfOk = !bf.skipped;
                bool bbOk = (bbStatus == "ok");

                // Kiem tra tinh dung cua chu trinh va so khop giua cac giai thuat
                bool tourOk = verifyTour(n, dist, gr.path, gr.totalCost);
                if (bfOk && !verifyTour(n, dist, bf.path, bf.totalCost)) tourOk = false;
                if (bbOk && !verifyTour(n, dist, bb.path, bb.totalCost)) tourOk = false;

                bool hasOpt = (bfOk || bbOk);
                double optCost = bfOk ? bf.totalCost : (bbOk ? bb.totalCost : 0.0);

                string bfCheck = "na";
                string bbCheck = "na";
                string grCheck = "na";

                if (bfOk && bbOk) {
                    bool match = tourOk && (fabs(bf.totalCost - bb.totalCost) <= 1e-6);
                    bfCheck = match ? "pass" : "fail";
                    bbCheck = match ? "pass" : "fail";
                    if (!match) ++failChecks;
                } else if (bfOk) {
                    bfCheck = verifyTour(n, dist, bf.path, bf.totalCost) ? "ok_single" : "fail";
                    if (bfCheck == "fail") ++failChecks;
                } else if (bbOk) {
                    bbCheck = verifyTour(n, dist, bb.path, bb.totalCost) ? "ok_single" : "fail";
                    if (bbCheck == "fail") ++failChecks;
                }

                if (hasOpt) {
                    bool gValid = verifyTour(n, dist, gr.path, gr.totalCost)
                                  && (gr.totalCost + 1e-6 >= optCost);
                    grCheck = gValid ? "pass" : "fail";
                    if (!gValid) ++failChecks;
                } else {
                    grCheck = verifyTour(n, dist, gr.path, gr.totalCost) ? "ok_tour" : "fail";
                    if (grCheck == "fail") ++failChecks;
                }

                // Ghi dong BruteForce
                RawRow rBf;
                rBf.file = shortName;
                rBf.n = n;
                rBf.type = sp.type;
                rBf.run = r;
                rBf.algo = "BruteForce";
                rBf.status = bfOk ? "ok" : "skipped";
                if (bfOk) {
                    rBf.hasCost = true; rBf.cost = bf.totalCost;
                    rBf.hasGap = true; rBf.gapPct = 0.0;
                    rBf.hasTime = true; rBf.timeMs = bf.timeMs;
                    rBf.hasOps = true; rBf.ops = bf.basicOps;
                }
                rBf.check = bfCheck;
                rawRows.push_back(rBf);
                if (bfOk) groups[make_tuple(rBf.algo, rBf.type, rBf.n)].push_back(rBf);

                // Ghi dong BranchAndBound
                RawRow rBb;
                rBb.file = shortName;
                rBb.n = n;
                rBb.type = sp.type;
                rBb.run = r;
                rBb.algo = "BranchAndBound";
                rBb.status = bbStatus;
                if (bbOk) {
                    rBb.hasCost = true; rBb.cost = bb.totalCost;
                    rBb.hasGap = true; rBb.gapPct = 0.0;
                    rBb.hasTime = true; rBb.timeMs = bb.timeMs;
                    rBb.hasOps = true; rBb.ops = bb.basicOps;
                }
                rBb.check = bbCheck;
                rawRows.push_back(rBb);
                if (bbOk) groups[make_tuple(rBb.algo, rBb.type, rBb.n)].push_back(rBb);

                // Ghi dong Greedy
                RawRow rGr;
                rGr.file = shortName;
                rGr.n = n;
                rGr.type = sp.type;
                rGr.run = r;
                rGr.algo = "Greedy";
                rGr.status = "ok";
                rGr.hasCost = true; rGr.cost = gr.totalCost;
                if (hasOpt) {
                    if (optCost > 0.0) {
                        rGr.hasGap = true;
                        rGr.gapPct = (gr.totalCost - optCost) / optCost * 100.0;
                    } else if (fabs(gr.totalCost) < 1e-9) {
                        rGr.hasGap = true;
                        rGr.gapPct = 0.0;
                    }
                }
                rGr.hasTime = true; rGr.timeMs = gr.timeMs;
                rGr.hasOps = true; rGr.ops = gr.basicOps;
                rGr.check = grCheck;
                rawRows.push_back(rGr);
                groups[make_tuple(rGr.algo, rGr.type, rGr.n)].push_back(rGr);
            }

            if (fileAnyTimeoutLogged) {
                ++timeoutEvents;
                cout << sp.type << "_" << sp.idx << "(BnB:TIMEOUT) " << flush;
            } else {
                cout << sp.type << "_" << sp.idx << "(ok) " << flush;
            }
        }
        cout << "\n";
    }

    // Xuat data/results_raw.csv
    ofstream fraw(RAW_CSV.c_str());
    if (!fraw.is_open()) {
        cerr << "[LOI] Khong mo duoc file ghi: " << RAW_CSV << "\n";
        return 1;
    }
    fraw << "file,n,type,run,algo,status,cost,gap_pct,time_ms,ops,check\n";
    for (size_t i = 0; i < rawRows.size(); ++i) {
        const RawRow& row = rawRows[i];
        fraw << row.file << ","
             << row.n << ","
             << row.type << ","
             << row.run << ","
             << row.algo << ","
             << row.status << ",";
        if (row.hasCost) fraw << fixed << setprecision(2) << row.cost;
        fraw << ",";
        if (row.hasGap) fraw << fixed << setprecision(4) << row.gapPct;
        fraw << ",";
        if (row.hasTime) fraw << fixed << setprecision(6) << row.timeMs;
        fraw << ",";
        if (row.hasOps) fraw << row.ops;
        fraw << "," << row.check << "\n";
    }
    fraw.close();

    // Xuat data/results_summary.csv
    ofstream fsum(SUMMARY_CSV.c_str());
    if (!fsum.is_open()) {
        cerr << "[LOI] Khong mo duoc file ghi: " << SUMMARY_CSV << "\n";
        return 1;
    }
    fsum << "algo,type,n,runs_ok,mean_time_ms,std_time_ms,mean_ops,std_ops,mean_gap_pct,std_gap_pct\n";
    for (map<tuple<string, string, int>, vector<RawRow>>::const_iterator it = groups.begin();
         it != groups.end(); ++it) {
        const string& algo = get<0>(it->first);
        const string& dtype = get<1>(it->first);
        int n = get<2>(it->first);
        const vector<RawRow>& rows = it->second;

        vector<double> ts, os, gs;
        for (size_t i = 0; i < rows.size(); ++i) {
            if (rows[i].hasTime) ts.push_back(rows[i].timeMs);
            if (rows[i].hasOps) os.push_back(static_cast<double>(rows[i].ops));
            if (rows[i].hasGap) gs.push_back(rows[i].gapPct);
        }

        pair<double, double> tStat = calcMeanStd(ts);
        pair<double, double> oStat = calcMeanStd(os);

        fsum << algo << "," << dtype << "," << n << "," << rows.size() << ","
             << fixed << setprecision(6) << tStat.first << "," << tStat.second << ","
             << setprecision(2) << oStat.first << "," << oStat.second << ",";
        if (!gs.empty()) {
            pair<double, double> gStat = calcMeanStd(gs);
            fsum << fixed << setprecision(4) << gStat.first << "," << gStat.second;
        } else {
            fsum << ",";
        }
        fsum << "\n";
    }
    fsum.close();

    cout << "\n=== 3. TONG KET ===\n";
    cout << "Tong so file test : " << totalFiles << "\n";
    cout << "Tong so dong raw  : " << rawRows.size() << " (" << RAW_CSV << ")\n";
    cout << "Tong so nhom tom tat: " << groups.size() << " (" << SUMMARY_CSV << ")\n";
    cout << "So file BnB timeout : " << timeoutEvents << "\n";
    cout << "So loi kiem chung : " << failChecks << "\n";
    return (failChecks == 0) ? 0 : 2;
}