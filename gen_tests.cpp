#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Tao ten file chuan: tests/bench/n004_random_01.txt
string makeFileName(const string& dir, int n, const string& type, int idx) {
    ostringstream oss;
    oss << dir << "/n" << setw(3) << setfill('0') << n
        << "_" << type << "_" << setw(2) << setfill('0') << idx << ".txt";
    return oss.str();
}

// Ghi ma tran khoang cach n x n ra file theo dung dinh dang input.txt
bool writeTestFile(const string& path, const vector<vector<int>>& dist) {
    ofstream out(path.c_str());
    if (!out.is_open()) {
        cerr << "[LOI] Khong mo duoc file de ghi: " << path << "\n";
        return false;
    }

    int n = static_cast<int>(dist.size());
    out << n << "\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (j > 0) out << " ";
            out << dist[i][j];
        }
        out << "\n";
    }
    return true;
}

// Sinh ma tran TSP bat doi xung ngau nhien voi trong so nguyen [minW, maxW]
vector<vector<int>> genRandomMatrix(int n, int minW, int maxW, mt19937& rng) {
    uniform_int_distribution<int> weightDist(minW, maxW);
    vector<vector<int>> dist(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i != j) {
                dist[i][j] = weightDist(rng);
            }
        }
    }
    return dist;
}

// Truong hop tot nhat cho Nhanh can: chu trinh 0->1->...->n-1->0 rat re (1),
// cac canh con lai rat lon [80, 100] de cat tia manh ngay sau nghiem dau tien.
vector<vector<int>> genBestCaseMatrix(int n, mt19937& rng) {
    uniform_int_distribution<int> highDist(80, 100);
    vector<vector<int>> dist(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i != j) {
                dist[i][j] = (j == (i + 1) % n) ? 1 : highDist(rng);
            }
        }
    }
    return dist;
}

// Truong hop xau nhat cho Nhanh can: trong so gan deu [90, 100],
// khien can duoi sat nghiem toi uu va han che kha nang cat tia.
vector<vector<int>> genWorstCaseMatrix(int n, mt19937& rng) {
    return genRandomMatrix(n, 90, 100, rng);
}

int main() {
    const unsigned int SEED = 42;
    const string OUT_DIR = "tests/bench";
    mt19937 rng(SEED);

    // 16 muc kich thuoc:
    // - n = 4..11 (8 muc): chay du ca 3 giai thuat (Vet can, Nhanh can, Tham lam)
    // - n = 12..18 (4 muc): chay Nhanh can + Tham lam
    // - n = 25..200 (4 muc): chay Tham lam de thay ro duong O(n^2)
    vector<int> sizes = {4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 16, 18, 25, 50, 100, 200};

    int totalFiles = 0;
    for (size_t s = 0; s < sizes.size(); ++s) {
        int n = sizes[s];

        for (int k = 1; k <= 3; ++k) {
            string path = makeFileName(OUT_DIR, n, "random", k);
            if (!writeTestFile(path, genRandomMatrix(n, 1, 100, rng))) return 1;
            ++totalFiles;
        }

        string bestPath = makeFileName(OUT_DIR, n, "best", 1);
        if (!writeTestFile(bestPath, genBestCaseMatrix(n, rng))) return 1;
        ++totalFiles;

        string worstPath = makeFileName(OUT_DIR, n, "worst", 1);
        if (!writeTestFile(worstPath, genWorstCaseMatrix(n, rng))) return 1;
        ++totalFiles;
    }

    cout << "[OK] Da sinh " << totalFiles << " file test tai '" << OUT_DIR
         << "' (SEED = " << SEED << ").\n";
    return 0;
}