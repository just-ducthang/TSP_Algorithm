// Bai: 847. Shortest Path Visiting All Nodes (LeetCode - Hard)
// Ky thuat: BFS da nguon + Bitmask (trang thai (u, mask))
// Thoi gian: O(|E| * 2^n), xau nhat O(n^2 * 2^n) | Bo nho: O(n * 2^n)

#include <queue>
#include <utility>
#include <vector>

using namespace std;

class Solution {
public:
    int shortestPathLength(vector<vector<int>>& graph) {
        int n = static_cast<int>(graph.size());
        if (n <= 1) return 0; // Truong hop bien: 1 dinh khong can di chuyen

        int fullMask = (1 << n) - 1;
        queue<pair<int, int>> q;
        vector<vector<char>> visited(n, vector<char>(1 << n, 0));

        // Khoi tao BFS dong thoi tu moi dinh
        for (int i = 0; i < n; ++i) {
            int startMask = 1 << i;
            q.push({i, startMask});
            visited[i][startMask] = 1;
        }

        int steps = 0;
        while (!q.empty()) {
            int sz = static_cast<int>(q.size());
            for (int i = 0; i < sz; ++i) {
                pair<int, int> cur = q.front();
                q.pop();
                int u = cur.first;
                int mask = cur.second;

                for (int v : graph[u]) {
                    int nextMask = mask | (1 << v);
                    if (nextMask == fullMask) {
                        return steps + 1;
                    }
                    if (!visited[v][nextMask]) {
                        visited[v][nextMask] = 1;
                        q.push({v, nextMask});
                    }
                }
            }
            ++steps;
        }
        return 0;
    }
};

#ifdef LOCAL
#include <iostream>

int main() {
    Solution sol;
    vector<vector<int>> g1 = {{1, 2, 3}, {0}, {0}, {0}};
    vector<vector<int>> g2 = {{1}, {0, 2, 4}, {1, 3, 4}, {2}, {1, 2}};
    vector<vector<int>> g3 = {{}};

    cout << "Test 1: " << sol.shortestPathLength(g1) << " (ky vong: 4)\n";
    cout << "Test 2: " << sol.shortestPathLength(g2) << " (ky vong: 4)\n";
    cout << "Test 3: " << sol.shortestPathLength(g3) << " (ky vong: 0)\n";
    return 0;
}
#endif