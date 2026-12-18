#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <limits>
#include <iomanip>
#include <cmath>
#include <cstdio>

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

    // Kiem tra so luong thanh pho n (phai la so nguyen >= 2, khong nhan so thuc hoac ky tu dinh kem)
    string nToken;
    if (!(fin >> nToken)) {
        errorMsg = "LOI DU LIEU: File rong hoac khong doc duoc gia tri 'n'.";
        fin.close();
        return false;
    }

    size_t pos = 0;
    try {
        long long tempN = stoll(nToken, &pos);
        if (pos != nToken.size()) {
            errorMsg = "LOI DU LIEU: Gia tri 'n' o dong dau khong phai so nguyen ('" + nToken + "').";
            fin.close();
            return false;
        }
        if (tempN < 2) {
            errorMsg = "LOI DU LIEU: So thanh pho n phai >= 2 (gia tri doc duoc: " + nToken + ").";
            fin.close();
            return false;
        }
        if (tempN > numeric_limits<int>::max()) {
            errorMsg = "LOI DU LIEU: So thanh pho n vuot qua gioi han kieu int (gia tri doc duoc: " + nToken + ").";
            fin.close();
            return false;
        }
        n = static_cast<int>(tempN);
    } catch (...) {
        errorMsg = "LOI DU LIEU: Gia tri 'n' o dong dau khong phai so nguyen ('" + nToken + "').";
        fin.close();
        return false;
    }

    // Doc ma tran n x n va bat loi thieu so, sai kieu du lieu, NaN/Inf, trong so am hoac duong cheo khac 0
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
            if (!std::isfinite(val)) {
                errorMsg = "LOI DU LIEU: Gia tri khong hop le (NaN/Inf) tai hang "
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

// Giai thuat 1: Vet can (Brute Force) - Do phuc tap O(n!)
TSPResult solveBruteForce(int n, const vector<vector<double>>& dist) {
    TSPResult res;
    res.algoName = "Vet can (Brute Force)";
    res.totalCost = 0.0;
    res.timeMs = 0.0;
    res.basicOps = 0;
    res.skipped = false;

    // Bo qua neu N > 11 de tranh treo may do do phuc tap giai thua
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

// Ham de quy quay lui co cat tia danh cho giai thuat Nhanh can
void branchAndBoundRec(int n,
                       const vector<vector<double>>& dist,
                       const vector<double>& minOut,
                       int level,
                       double currentCost,
                       double currentBound,
                       vector<bool>& visited,
                       vector<int>& currentPath,
                       double& bestCost,
                       vector<int>& bestPath,
                       long long& basicOps) {
    // Khi da di qua du n thanh pho, cong them chi phi quay ve dinh 0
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

            // Chi mo rong nhanh neu can duoi van nho hon ky luc tot nhat hien tai
            if (nextBound < bestCost) {
                visited[v] = true;
                currentPath[level] = v;

                branchAndBoundRec(n, dist, minOut, level + 1, nextCost, nextBound,
                                  visited, currentPath, bestCost, bestPath, basicOps);

                visited[v] = false;
            }
        }
    }
}

// Giai thuat 2: Nhanh can (Branch and Bound)
TSPResult solveBranchAndBound(int n, const vector<vector<double>>& dist) {
    TSPResult res;
    res.algoName = "Nhanh can (Branch and Bound)";
    res.totalCost = 0.0;
    res.timeMs = 0.0;
    res.basicOps = 0;
    res.skipped = false;

    // Bo qua neu N > 18 de tranh vuot nguong thoi gian trong truong hop xau nhat
    if (n > 18) {
        res.skipped = true;
        res.note = "Bo qua (N > 18 vuot nguong an toan cho giai thuat Nhanh can)";
        return res;
    }

    auto start = chrono::high_resolution_clock::now();

    // Tinh canh di ra nho nhat tai moi dinh de uoc luong can duoi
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

    branchAndBoundRec(n, dist, minOut, 1, 0.0, initialBound,
                      visited, currentPath, bestCost, bestPath, res.basicOps);

    auto end = chrono::high_resolution_clock::now();

    res.path = bestPath;
    res.totalCost = bestCost;
    res.timeMs = chrono::duration<double, milli>(end - start).count();
    res.note = "Loi giai toi uu chinh xac (co cat tia)";

    return res;
}

// Giai thuat 3: Tham lam lang gieng gan nhat (Greedy) - O(n^2)
TSPResult solveGreedy(int n, const vector<vector<double>>& dist) {
    TSPResult res;
    res.algoName = "Tham lam (Nearest Neighbor)";
    res.totalCost = 0.0;
    res.timeMs = 0.0;
    res.basicOps = 0;
    res.skipped = false;

    auto start = chrono::high_resolution_clock::now();

    vector<bool> visited(n, false);
    int curr = 0;
    visited[curr] = true;
    res.path.push_back(curr);

    // Tai moi buoc, chon thanh pho chua tham co khoang cach gan nhat
    for (int step = 1; step < n; ++step) {
        int nextCity = -1;
        double minDist = numeric_limits<double>::infinity();

        for (int v = 0; v < n; ++v) {
            res.basicOps++;
            if (!visited[v] && dist[curr][v] < minDist) {
                minDist = dist[curr][v];
                nextCity = v;
                res.basicOps++;
            }
        }

        visited[nextCity] = true;
        res.totalCost += minDist;
        res.path.push_back(nextCity);
        curr = nextCity;
        res.basicOps++;
    }

    // Quay ve thanh pho xuat phat 0
    res.totalCost += dist[curr][0];
    res.path.push_back(0);
    res.basicOps++;

    auto end = chrono::high_resolution_clock::now();

    res.timeMs = chrono::duration<double, milli>(end - start).count();
    res.note = "Loi giai gan dung (Heuristic)";

    return res;
}

// Xuat hinh anh do thi va hanh trinh tot nhat ra file tour.svg
void exportTourToSVG(int n, const vector<TSPResult>& results, const string& svgFilename) {
    // Chon ket qua tot nhat trong cac giai thuat da chay de ve hanh trinh
    const TSPResult* bestRes = nullptr;
    for (size_t i = 0; i < results.size(); ++i) {
        if (!results[i].skipped && !results[i].path.empty()) {
            if (bestRes == nullptr || results[i].totalCost < bestRes->totalCost) {
                bestRes = &results[i];
            }
        }
    }
    if (bestRes == nullptr) {
        return;
    }

    const double PI = 3.14159265358979323846;
    const double width = 640.0;
    const double height = 640.0;
    const double cx = 320.0;
    const double cy = 340.0;
    const double radius = 220.0;

    // Tinh toa do cac dinh xep deu tren duong tron
    vector<double> x(n), y(n);
    for (int i = 0; i < n; ++i) {
        double angle = -PI / 2.0 + 2.0 * PI * i / n;
        x[i] = cx + radius * cos(angle);
        y[i] = cy + radius * sin(angle);
    }

    ofstream fsvg(svgFilename.c_str());
    if (!fsvg.is_open()) {
        return;
    }

    fsvg << "<svg xmlns='http://www.w3.org/2000/svg' width='" << width << "' height='" << height << "'>\n";
    fsvg << "<rect width='100%' height='100%' fill='#ffffff'/>\n";

    // Tieu de bieu do
    fsvg << "<text x='320' y='35' font-family='Arial' font-size='18' font-weight='bold' text-anchor='middle' fill='#1e293b'>"
         << "Hanh trinh TSP tot nhat (" << bestRes->algoName << ")</text>\n";
    fsvg << "<text x='320' y='60' font-family='Arial' font-size='14' text-anchor='middle' fill='#475569'>"
         << "So thanh pho n = " << n << " | Tong do dai = " << fixed << setprecision(2) << bestRes->totalCost << "</text>\n";

    // Ve tat ca cac canh mo lam nen (chi ve khi n <= 25 de tranh roi mat)
    if (n <= 25) {
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                fsvg << "<line x1='" << x[i] << "' y1='" << y[i] << "' x2='" << x[j] << "' y2='" << y[j]
                     << "' stroke='#e2e8f0' stroke-width='1'/>\n";
            }
        }
    }

    // Ve cac canh thuoc hanh trinh tot nhat bang mau do noi bat
    for (size_t i = 0; i + 1 < bestRes->path.size(); ++i) {
        int u = bestRes->path[i];
        int v = bestRes->path[i + 1];
        fsvg << "<line x1='" << x[u] << "' y1='" << y[u] << "' x2='" << x[v] << "' y2='" << y[v]
             << "' stroke='#ef4444' stroke-width='3'/>\n";
    }

    // Ve cac nut thanh pho va nhan chi so dinh
    for (int i = 0; i < n; ++i) {
        string fillColor = (i == 0) ? "#16a34a" : "#2563eb";
        fsvg << "<circle cx='" << x[i] << "' cy='" << y[i] << "' r='16' fill='" << fillColor
             << "' stroke='#ffffff' stroke-width='2'/>\n";
        fsvg << "<text x='" << x[i] << "' y='" << (y[i] + 5)
             << "' font-family='Arial' font-size='13' font-weight='bold' text-anchor='middle' fill='#ffffff'>"
             << i << "</text>\n";
    }

    fsvg << "</svg>\n";
    fsvg.close();
    cout << "[OK] Da xuat hinh anh do thi hanh trinh ra file '" << svgFilename << "'.\n";
}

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
        if (!results[i].skipped && !results[i].path.empty()) {
            if (bestCost < 0.0 || results[i].totalCost < bestCost) {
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
        ss << fixed << setprecision(2)
           << "Tong do dai        : " << r.totalCost << "\n";
        if (bestCost > 0.0) {
            double gap = (r.totalCost - bestCost) / bestCost * 100.0;
            ss << "Sai lech (%)       : " << gap << "%\n";
        } else if (fabs(r.totalCost) < 1e-9) {
            ss << "Sai lech (%)       : 0.00%\n";
        } else {
            ss << "Sai lech (%)       : N/A (chi phi toi uu = 0)\n";
        }
        ss << setprecision(4)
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
    const string SVG_FILE = "tour.svg";

    int n = 0;
    vector<vector<double>> dist;
    string errorMsg;

    // Doc va kiem tra du lieu dau vao tu file input.txt
    if (!readInputFromFile(INPUT_FILE, n, dist, errorMsg)) {
        writeErrorOutput(errorMsg, OUTPUT_FILE);
        if (std::remove(SVG_FILE.c_str()) == 0) {
            cout << "[OK] Da xoa file '" << SVG_FILE << "' cu de tranh nham lan.\n";
        }
        return 1;
    }

    // Chay day du 3 giai thuat va luu ket qua
    vector<TSPResult> results;
    results.push_back(solveBruteForce(n, dist));
    results.push_back(solveBranchAndBound(n, dist));
    results.push_back(solveGreedy(n, dist));

    // Xuat ket qua dong thoi ra man hinh, file output.txt va hinh anh tour.svg
    writeSuccessOutput(n, dist, results, OUTPUT_FILE);
    exportTourToSVG(n, results, SVG_FILE);

    return 0;
}