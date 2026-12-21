// Bai: Hamiltonian Flights (CSES Problem Set)
// Ky thuat: Bitmask DP dem duong di Hamilton co cat tia + gom canh song song
// Thoi gian: O((n + m) * 2^(n-2)) ~ O(n^2 * 2^(n-2)) | Bo nho: ~40 MB (mang tinh)

#include <iostream>
#include <utility>
#include <vector>

using namespace std;

const int MOD = 1000000007;
const int MAXN = 20;

// Chi luu cac mask tren tap dinh {0..n-2} (toi da 2^19) va ket thuc o u in [0..n-2]
int dp[1 << (MAXN - 1)][MAXN - 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    int edgeCnt[MAXN][MAXN] = {};
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        --a;
        --b;
        // Bo qua khuyen, canh quay lai dinh dau 0, hoac canh di ra tu dinh dich n-1
        if (a == b || b == 0 || a == n - 1) continue;
        edgeCnt[a][b]++;
    }

    // Gom danh sach canh trung nhau thanh cap (dinh_ke, so_canh) cho cac dinh trung gian 1..n-2
    vector<vector<pair<int, int>>> adj(n - 1);
    for (int u = 0; u < n - 1; ++u) {
        for (int v = 1; v < n - 1; ++v) {
            if (u != v && edgeCnt[u][v] > 0) {
                adj[u].push_back({v, edgeCnt[u][v]});
            }
        }
    }

    dp[1][0] = 1; // Xuat phat tai dinh 0 (bit 0 duoc bat)
    int fullWithoutEnd = (1 << (n - 1)) - 1;

    // Chi duyet cac mask luon chua dinh 0 (so le) va chua duyet het tap trung gian
    for (int mask = 1; mask < fullWithoutEnd; mask += 2) {
        for (int u = 0; u < n - 1; ++u) {
            if (!(mask & (1 << u))) continue;
            int cur = dp[mask][u];
            if (cur == 0) continue;

            for (size_t i = 0; i < adj[u].size(); ++i) {
                int v = adj[u][i].first;
                if (mask & (1 << v)) continue;
                int w = adj[u][i].second;
                int nextMask = mask | (1 << v);
                int& target = dp[nextMask][v];

                if (w == 1) {
                    int val = target + cur;
                    if (val >= MOD) val -= MOD;
                    target = val;
                } else {
                    target = static_cast<int>((target + 1LL * cur * w) % MOD);
                }
            }
        }
    }

    // Buoc cuoi: tu moi dinh u da di qua du {0..n-2} di sang dinh dich n-1
    long long ans = 0;
    for (int u = 0; u < n - 1; ++u) {
        int w = edgeCnt[u][n - 1];
        if (w > 0 && dp[fullWithoutEnd][u] > 0) {
            ans = (ans + 1LL * dp[fullWithoutEnd][u] * w) % MOD;
        }
    }

    cout << ans << '\n';
    return 0;
}