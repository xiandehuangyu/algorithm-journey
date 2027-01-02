// 每个格子写着下一步往哪里走：1 右，2 左，3 下，4 上。花 1 块钱可以改一个格子的方向，每个格子只能改一次。
// 要从左上角顺着方向走到右下角，最少花几块钱
// 对应原库：class062/Code04_MinimumCostToMakeAtLeastOneValidPath.java
// 测试链接：https://leetcode.cn/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/
//
// 输入：第一行 n m；接下来 n 行，每行 m 个数（1 <= n, m <= 100）
// 输出：最少的钱
// 样例输入：
// 3 3
// 1 1 3
// 3 2 2
// 1 1 4
// 样例输出：
// 0

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int dx[5] = {0, 0, 0, 1, -1}, dy[5] = {0, 1, -1, 0, 0};  // 顺序和题目的 1 右、2 左、3 下、4 上对应，0 不用

int minCost(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    vector<vector<int>> dist(n, vector<int>(m, INT_MAX));
    deque<pair<int, int>> q;
    dist[0][0] = 0;
    q.push_back({0, 0});
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop_front();
        if (x == n - 1 && y == m - 1) break;
        for (int k = 1; k <= 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx == n || ny < 0 || ny == m) continue;
            // 四个方向都能走：顺着箭头不花钱，不顺着就要改箭头，花 1。
            // 最便宜的路不会两次经过同一格，所以"只能改一次"不用管
            int w = grid[x][y] == k ? 0 : 1;
            // 一格可能先被花 1 的走到，后来又被花 0 的走到，变得更小。所以要比较大小，不能走到过就跳过
            if (dist[x][y] + w >= dist[nx][ny]) continue;
            dist[nx][ny] = dist[x][y] + w;
            if (w == 0) q.push_front({nx, ny});
            else q.push_back({nx, ny});
        }
    }
    return dist[n - 1][m - 1];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n, vector<int>(m));
    for (auto& row : g)
        for (int& x : row) cin >> x;
    cout << minCost(g) << "\n";
    return 0;
}
