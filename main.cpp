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

// Cau truc luu ket qua thuc thi cua mot giai thuat TSP
struct TSPResult {
    string algoName;
    vector<int> path;
    double totalCost;
    double timeMs;
    long long basicOps;
    bool skipped;
    string note;
};

// Doc du lieu tu input.txt va kiem tra tinh hop le cua ma tran khoang cach
bool readInputFromFile(const string& filename, int& n, vector<vector<double>>& dist, string& errorMsg) {
    n = 0;
    dist.clear();

    ifstream fin(filename.c_str());
    if (!fin.is_open()) {
        errorMsg = "LOI FILE: Khong tim thay hoac khong mo duoc file '" + filename + "'.";
        return false;
    }

    // Kiem tra so luong thanh pho n (phai la so nguyen >= 2)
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

    // Doc ma tran n x n va bat loi thieu so, sai kieu du lieu, trong so am hoac duong cheo khac 0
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

    // Kiem tra du lieu du thua nam ngoai ma tran n x n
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

// [Tran Duc Thang] Giai thuat Vet can (Brute Force) - Do phuc tap O(n!)
TSPResult solveBruteForce(int n, const vector<vector<double>>& dist) {
    TSPResult res;
    res.algoName = "Vet can (Brute Force)";
    res.totalCost = 0.0;
    res.timeMs = 0.0;
    res.basicOps = 0;
    res.skipped = false;

    // Bo qua neu N > 11 de tranh treo may do do phuc tap giai thua O(n!)
    if (n > 11) {
        res.skipped = true;
        res.note = "Bo qua (N > 11 vuot nguong thoi gian cho giai thuat O(n!))";
        return res;
    }

    auto start = chrono::high_resolution_clock::now();

    // Co dinh dinh xuat phat la 0, tao danh sach cac dinh 1..n-1 de sinh hoan vi
    vector<int> perm;
    for (int i = 1; i < n; ++i) {
        perm.push_back(i);
    }

    double bestCost = numeric_limits<double>::infinity();
    vector<int> bestPerm = perm;

    // Duyet tat ca (n - 1)! hoan vi va cap nhat hanh trinh co tong chi phi nho nhat
    do {
        double currentCost = dist[0][perm[0]];
        res.basicOps++;

        for (int i = 0; i < n - 2; ++i) {
            currentCost += dist[perm[i]][perm[i + 1]];
            res.basicOps++;
        }
        currentCost += dist[perm.back()][0];
        res.basicOps++;

        res.basicOps++;
        if (currentCost < bestCost) {
            bestCost = currentCost;
            bestPerm = perm;
        }
    } while (next_permutation(perm.begin(), perm.end()));

    auto end = chrono::high_resolution_clock::now();

    // Khoi phuc chu trinh khep kin: 0 -> ... -> 0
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

// [Nguyen The Hoang Anh] Dan ham solveBranchAndBound(int n, const vector<vector<double>>& dist) vao day

// [Vo Pham Hoang Huy] Dan ham solveGreedy(int n, const vector<vector<double>>& dist) vao day

// Xuat thong bao loi ra man hinh va file output.txt khi du lieu dau vao khong hop le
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

// Xuat ket qua thuc thi cua cac giai thuat ra man hinh va file output.txt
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

    // Tim chi phi tot nhat lam moc tinh ti le sai lech (%) cho giai thuat gan dung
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

    cout << ss.str();

    ofstream fout(outFilename.c_str());
    if (fout.is_open()) {
        fout << ss.str();
        fout.close();
        cout << "\n[OK] Da xuat toan bo ket qua ra file '" << outFilename << "'.\n";
    } else {
        cout << "\n[CANH BAO] Khong the mo file '" << outFilename << "' de ghi ket qua.\n";
    }
}

int main() {
    const string INPUT_FILE = "input.txt";
    const string OUTPUT_FILE = "output.txt";

    int n = 0;
    vector<vector<double>> dist;
    string errorMsg;

    // Doc va kiem tra du lieu dau vao tu file input.txt
    if (!readInputFromFile(INPUT_FILE, n, dist, errorMsg)) {
        writeErrorOutput(errorMsg, OUTPUT_FILE);
        return 1;
    }

    // Chay cac giai thuat va luu ket qua
    vector<TSPResult> results;
    results.push_back(solveBruteForce(n, dist));

    // dan code vao xong thi bo cmt phan nay ra
    // results.push_back(solveBranchAndBound(n, dist));
    // results.push_back(solveGreedy(n, dist));

    // Xuat ket qua dong thoi ra man hinh va file output.txt
    writeSuccessOutput(n, dist, results, OUTPUT_FILE);

    return 0;
}