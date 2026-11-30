#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <limits>
#include <iomanip>

using namespace std;

// ============================================================================
// PHAN 1: CAU TRUC DU LIEU CHUNG (THUAN DU LIEU, KHONG OOP)
// ============================================================================
struct TSPResult {
    string algoName;      // Ten giai thuat
    vector<int> path;     // Hanh trinh khep kin (vd: 0 -> 2 -> 3 -> 1 -> 0)
    double totalCost;     // Tong do dai hanh trinh
    double timeMs;        // Thoi gian thuc thi (mili giay)
    long long basicOps;   // So phep toan co ban (gan, cong, so sanh)
    bool skipped;         // True neu bo qua do vuot nguong an toan
    string note;          // Ghi chu trang thai
};

// ============================================================================
// PHAN 2: DOC VA KIEM TRA DU LIEU TU FILE input.txt (KHONG NHAP TAY)
// ============================================================================
bool readInputFromFile(const string& filename, int& n, vector<vector<double>>& dist, string& errorMsg) {
    n = 0;
    dist.clear();

    ifstream fin(filename.c_str());
    if (!fin.is_open()) {
        errorMsg = "LOI FILE: Khong tim thay hoac khong mo duoc file '" + filename + "'.";
        return false;
    }

    // 1. Doc so luong thanh pho n
    if (!(fin >> n)) {
        errorMsg = "LOI DU LIEU: File rong hoac gia tri 'n' o dong dau khong phai so nguyen.";
        fin.close();
        return false;
    }

    if (n < 2) {
        errorMsg = "LOI DU LIEU: So thanh pho n phai >= 2 (gia tri doc duoc: " + to_string(n) + ").";
        fin.close();
        return false;
    }

    // 2. Doc ma tran khoang cach n x n va kiem tra tinh hop le
    dist.assign(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            double val;
            if (!(fin >> val)) {
                errorMsg = "LOI DU LIEU: Thieu phan tu hoac sai dinh dang so tai hang "
                           + to_string(i + 1) + ", cot " + to_string(j + 1) + ".";
                fin.close();
                return false;
            }
            if (val < 0.0) {
                errorMsg = "LOI DU LIEU: Khoang cach khong duoc am (gia tri am tai hang "
                           + to_string(i + 1) + ", cot " + to_string(j + 1) + ").";
                fin.close();
                return false;
            }
            if (i == j && val != 0.0) {
                errorMsg = "LOI DU LIEU: Khoang cach tu thanh pho " + to_string(i)
                           + " den chinh no phai bang 0.";
                fin.close();
                return false;
            }
            dist[i][j] = val;
        }
    }

    // 3. Kiem tra du lieu du thua sau ma tran n x n
    string extra;
    if (fin >> extra) {
        errorMsg = "LOI DU LIEU: File chua nhieu du lieu hon ma tran "
                   + to_string(n) + "x" + to_string(n) + " da khai bao.";
        fin.close();
        return false;
    }

    fin.close();
    return true;
}

// ============================================================================
// PHAN 3: CAC GIAI THUAT GIAI BAI TOAN TSP
// ============================================================================

// [THANH VIEN 1] Giai thuat 1: Vet can (Brute Force) - Chinh xac O(n!)
TSPResult solveBruteForce(int n, const vector<vector<double>>& dist) {
    TSPResult res;
    res.algoName = "Vet can (Brute Force)";
    res.totalCost = 0.0;
    res.timeMs = 0.0;
    res.basicOps = 0;
    res.skipped = false;

    // Chan nguong an toan N > 11 de tranh treo may
    if (n > 11) {
        res.skipped = true;
        res.note = "Bo qua (N > 11 vuot nguong thoi gian cho giai thuat O(n!))";
        return res;
    }

    auto start = chrono::high_resolution_clock::now();

    vector<int> perm;
    for (int i = 1; i < n; ++i) {
        perm.push_back(i);
    }

    double bestCost = numeric_limits<double>::infinity();
    vector<int> bestPerm = perm;

    do {
        double currentCost = dist[0][perm[0]];
        res.basicOps++; // Phep gan khoi tao

        for (int i = 0; i < n - 2; ++i) {
            currentCost += dist[perm[i]][perm[i + 1]];
            res.basicOps++; // Phep cong don
        }
        currentCost += dist[perm.back()][0];
        res.basicOps++; // Phep cong quay ve 0

        res.basicOps++; // Phep so sanh
        if (currentCost < bestCost) {
            bestCost = currentCost;
            bestPerm = perm;
        }
    } while (next_permutation(perm.begin(), perm.end()));

    auto end = chrono::high_resolution_clock::now();

    res.path.push_back(0);
    for (int i = 0; i < (int)bestPerm.size(); ++i) {
        res.path.push_back(bestPerm[i]);
    }
    res.path.push_back(0);

    res.totalCost = bestCost;
    res.timeMs = chrono::duration<double, milli>(end - start).count();
    res.note = "Loi giai toi uu chinh xac";

    return res;
}

// [THANH VIEN 2] Dan ham solveBranchAndBound(int n, const vector<vector<double>>& dist) vao day

// [THANH VIEN 3] Dan ham solveGreedy(int n, const vector<vector<double>>& dist) vao day

// ============================================================================
// PHAN 4: XUAT KET QUA RA MAN HINH CONSOLE VA FILE output.txt
// ============================================================================
void writeErrorOutput(const string& errorMsg, const string& outFilename) {
    cout << "\n======================================================\n";
    cout << "KET QUA KIEM TRA DU LIEU: THAT BAI\n";
    cout << errorMsg << "\n";
    cout << "Vui long kiem tra lai noi dung file input.txt!\n";
    cout << "======================================================\n";

    ofstream fout(outFilename.c_str());
    if (fout.is_open()) {
        fout << "TRANG THAI: THAT BAI\n";
        fout << errorMsg << "\n";
        fout.close();
        cout << "[OK] Da ghi thong bao loi ra file '" << outFilename << "'.\n";
    }
}

void writeSuccessOutput(int n,
                        const vector<vector<double>>& dist,
                        const vector<TSPResult>& results,
                        const string& outFilename) {
    stringstream ss;
    ss << "==============================================================\n";
    ss << "KET QUA GIAI BAI TOAN NGUOI BAN HANG (TSP) - DOC TU input.txt\n";
    ss << "So luong thanh pho (n): " << n << "\n";
    ss << "==============================================================\n\n";

    ss << "Ma tran khoang cach doc duoc:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            ss << setw(8) << fixed << setprecision(2) << dist[i][j];
        }
        ss << "\n";
    }

    double bestCost = -1.0;
    for (size_t i = 0; i < results.size(); ++i) {
        if (!results[i].skipped && results[i].totalCost > 0) {
            if (bestCost < 0 || results[i].totalCost < bestCost) {
                bestCost = results[i].totalCost;
            }
        }
    }

    for (size_t i = 0; i < results.size(); ++i) {
        const TSPResult& r = results[i];
        ss << "\n--------------------------------------------------------------\n";
        ss << "Giai thuat         : " << r.algoName << "\n";
        if (r.skipped) {
            ss << "Trang thai         : " << r.note << "\n";
            continue;
        }
        ss << "Hanh trinh         : ";
        for (size_t j = 0; j < r.path.size(); ++j) {
            ss << r.path[j] << (j + 1 < r.path.size() ? " -> " : "\n");
        }
        double gap = (bestCost > 0) ? ((r.totalCost - bestCost) / bestCost * 100.0) : 0.0;
        ss << fixed << setprecision(2)
           << "Tong do dai        : " << r.totalCost << "\n"
           << "Sai lech (%)       : " << gap << "%\n"
           << setprecision(4)
           << "Thoi gian thuc thi : " << r.timeMs << " ms\n"
           << "So phep toan co ban: " << r.basicOps << "\n"
           << "Ghi chu            : " << r.note << "\n";
    }
    ss << "--------------------------------------------------------------\n";

    // 1. Xuat ra man hinh Console
    cout << ss.str();

    // 2. Xuat ra file output.txt
    ofstream fout(outFilename.c_str());
    if (fout.is_open()) {
        fout << ss.str();
        fout.close();
        cout << "\n[OK] Da xuat toan bo ket qua ra file '" << outFilename << "'.\n";
    } else {
        cout << "\n[CANH BAO] Khong the mo file '" << outFilename << "' de ghi ket qua.\n";
    }
}

// ============================================================================
// PHAN 5: CHUONG TRINH CHINH
// ============================================================================
int main() {
    const string INPUT_FILE = "input.txt";
    const string OUTPUT_FILE = "output.txt";

    int n = 0;
    vector<vector<double>> dist;
    string errorMsg;

    // 1. Doc va kiem tra du lieu tu file input.txt
    if (!readInputFromFile(INPUT_FILE, n, dist, errorMsg)) {
        writeErrorOutput(errorMsg, OUTPUT_FILE);
        return 1;
    }

    // 2. Chay cac giai thuat
    vector<TSPResult> results;
    results.push_back(solveBruteForce(n, dist));

    // TODO (Khi TV2 va TV3 gui ham): Bo comment 2 dong duoi
    // results.push_back(solveBranchAndBound(n, dist));
    // results.push_back(solveGreedy(n, dist));

    // 3. Xuat ket qua ra ca man hinh va file output.txt
    writeSuccessOutput(n, dist, results, OUTPUT_FILE);

    return 0;
}