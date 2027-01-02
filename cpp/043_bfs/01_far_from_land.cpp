// n * n 的网格，1 是陆地，0 是海。每格海到最近的陆地要走几步（上下左右），这个步数最大是多少。
// 全是陆地或者全是海，返回 -1
// 对应原库：class062/Code01_AsFarFromLandAsPossible.java
// 测试链接：https://leetcode.cn/problems/as-far-from-land-as-possible/
//
// 输入：第一行 n；接下来 n 行，每行 n 个数（1 <= n <= 100）
// 输出：最大的步数
// 样例输入：
// 3
// 1 0 1
// 0 0 0
// 1 0 1
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};

int maxDistance(vector<vector<int>>& grid) {
    int n = grid.size(), ans = -1;
    vector<vector<int>> dist(n, vector<int>(n, -1));  // -1 表示还没有走到
    queue<pair<int, int>> q;
    // 所有的陆地同时出发，一开始全部放进队列，距离都是 0。谁先走到一格海，谁就是离它最近的陆地
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (grid[i][j]) dist[i][j] = 0, q.push({i, j});
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx == n || ny < 0 || ny == n || dist[nx][ny] != -1) continue;
            dist[nx][ny] = dist[x][y] + 1;
            ans = dist[nx][ny];  // 距离是从小到大走出来的，最后走到的那格最远，直接覆盖就行
            q.push({nx, ny});
        }
    }
    return ans;  // 全是陆地或者全是海时，没有哪格海被走到，还是 -1
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> g(n, vector<int>(n));
    for (auto& row : g)
        for (int& x : row) cin >> x;
    cout << maxDistance(g) << "\n";
    return 0;
}
