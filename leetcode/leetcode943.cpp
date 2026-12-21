// Bai: 943. Find the Shortest Superstring (LeetCode - Hard)
// Ky thuat: Quy dan ve TSP bat doi xung (overlap) + Bitmask DP + truy vet
// Thoi gian DP: O(n^2 * 2^n) | Bo nho: O(n * 2^n)

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    string shortestSuperstring(vector<string>& words) {
        int n = static_cast<int>(words.size());
        if (n == 1) return words[0];

        // Buoc 1: Tinh do chong lap lon nhat khi noi words[j] ngay sau words[i]
        vector<vector<int>> overlap(n, vector<int>(n, 0));
        for (int i = 0; i < n; ++i) {
            int lenI = static_cast<int>(words[i].size());
            for (int j = 0; j < n; ++j) {
                if (i == j) continue;
                int lenJ = static_cast<int>(words[j].size());
                int maxLen = min(lenI, lenJ);
                // Khong chuoi nao la chuoi con cua chuoi khac nen k <= maxLen - 1
                for (int k = maxLen - 1; k > 0; --k) {
                    if (words[i].compare(static_cast<size_t>(lenI - k),
                                         static_cast<size_t>(k),
                                         words[j], 0,
                                         static_cast<size_t>(k)) == 0) {
                        overlap[i][j] = k;
                        break;
                    }
                }
            }
        }

        // Buoc 2: Bitmask DP toi da hoa tong overlap
        int totalMasks = 1 << n;
        vector<vector<int>> dp(totalMasks, vector<int>(n, -1));
        vector<vector<int>> parent(totalMasks, vector<int>(n, -1));

        for (int i = 0; i < n; ++i) {
            dp[1 << i][i] = 0;
        }

        for (int mask = 1; mask < totalMasks; ++mask) {
            for (int i = 0; i < n; ++i) {
                if (!(mask & (1 << i)) || dp[mask][i] == -1) continue;
                for (int j = 0; j < n; ++j) {
                    if (mask & (1 << j)) continue;
                    int nextMask = mask | (1 << j);
                    int cand = dp[mask][i] + overlap[i][j];
                    if (cand > dp[nextMask][j]) {
                        dp[nextMask][j] = cand;
                        parent[nextMask][j] = i;
                    }
                }
            }
        }

        // Buoc 3: Chon dinh ket thuc tot nhat va truy vet
        int fullMask = totalMasks - 1;
        int bestEnd = 0;
        for (int i = 1; i < n; ++i) {
            if (dp[fullMask][i] > dp[fullMask][bestEnd]) {
                bestEnd = i;
            }
        }

        vector<int> order;
        int cur = bestEnd;
        int mask = fullMask;
        while (cur != -1) {
            order.push_back(cur);
            int prev = parent[mask][cur];
            mask ^= (1 << cur);
            cur = prev;
        }
        reverse(order.begin(), order.end());

        // Buoc 4: Ghep chuoi ket qua theo thu tu truy vet
        string res = words[order[0]];
        for (size_t k = 1; k < order.size(); ++k) {
            int u = order[k - 1];
            int v = order[k];
            res += words[v].substr(static_cast<size_t>(overlap[u][v]));
        }
        return res;
    }
};

#ifdef LOCAL
#include <iostream>

bool containsAll(const string& s, const vector<string>& words) {
    for (const string& w : words) {
        if (s.find(w) == string::npos) return false;
    }
    return true;
}

int main() {
    Solution sol;
    vector<string> w1 = {"alex", "loves", "leetcode"};
    vector<string> w2 = {"catg", "ctaagt", "gcta", "ttca", "atgcatc"};

    string r1 = sol.shortestSuperstring(w1);
    string r2 = sol.shortestSuperstring(w2);

    cout << "Test 1: " << r1 << " | len=" << r1.size()
         << " (ky vong: 17) | du tu: " << (containsAll(r1, w1) ? "OK" : "LOI") << "\n";
    cout << "Test 2: " << r2 << " | len=" << r2.size()
         << " (ky vong: 16) | du tu: " << (containsAll(r2, w2) ? "OK" : "LOI") << "\n";
    return 0;
}
#endif