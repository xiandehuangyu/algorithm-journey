// n * m 的网格，0 是空地，1 是障碍物。从左上角走到右下角（上下左右），最少要拆掉几个障碍物
// 对应原库：class062/Code03_MinimumObstacleRemovalToReachCorner.java
// 测试链接：https://leetcode.cn/problems/minimum-obstacle-removal-to-reach-corner/
//
// 输入：第一行 n m；接下来 n 行，每行 m 个数（2 <= n * m <= 100000，左上角和右下角都是 0）
// 输出：最少拆几个
// 样例输入：
// 3 3
// 0 1 1
// 1 1 0
// 1 1 0
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};

int minimumObstacles(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    vector<vector<int>> dist(n, vector<int>(m, INT_MAX));
    deque<pair<int, int>> q;
    dist[0][0] = 0;
    q.push_back({0, 0});
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop_front();
        if (x == n - 1 && y == m - 1) break;  // 终点出队时，距离已经是最小的了。注意是出队时，不是进队时
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx == n || ny < 0 || ny == m) continue;
            int w = grid[nx][ny];  // 走进空地不花钱，走进障碍物花 1
            // 能变小才更新，不要写成"走到过就跳过"。这道题里跳过碰巧也对，但是下一题 04_valid_path.cpp 就错了
            if (dist[x][y] + w >= dist[nx][ny]) continue;
            dist[nx][ny] = dist[x][y] + w;
            // 队列里必须从小到大：花 0 的和 (x, y) 一样近，要排到最前面；花 1 的更远，排到最后面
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
    cout << minimumObstacles(g) << "\n";
    return 0;
}
