// n * m 的格子，每格有一根柱子，给出高度。下雨之后一共能接多少水（最外面一圈接不住水）
// 对应原库：class062/Code05_TrappingRainWaterII.java
// 测试链接：https://leetcode.cn/problems/trapping-rain-water-ii/
//
// 输入：第一行 n m；接下来 n 行，每行 m 个数（1 <= n, m <= 200，0 <= 高度 <= 20000）
// 输出：能接多少水
// 样例输入：
// 3 6
// 1 4 3 1 3 2
// 3 2 1 3 2 4
// 2 3 3 2 3 1
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};

int trapRainWater(vector<vector<int>>& h) {
    int n = h.size(), m = h[0].size(), ans = 0;  // 最多 40000 * 20000 = 8e8，int 放得下
    vector<vector<bool>> seen(n, vector<bool>(m));
    // {水面高度, 行, 列}，小根堆，每次取水面最低的
    priority_queue<array<int, 3>, vector<array<int, 3>>, greater<array<int, 3>>> pq;
    // 从最外面一圈开始往里走。水要流出去，总要经过现在的这一圈，最低的地方就是漏水的地方
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (i == 0 || i == n - 1 || j == 0 || j == m - 1) pq.push({h[i][j], i, j}), seen[i][j] = true;
    while (!pq.empty()) {
        auto [w, x, y] = pq.top();
        pq.pop();
        ans += w - h[x][y];
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx == n || ny < 0 || ny == m || seen[nx][ny]) continue;
            seen[nx][ny] = true;
            // 往外流必须翻过 w：比 w 矮，就积水到 w；比 w 高，露出水面，以后要翻过的是它自己
            pq.push({max(w, h[nx][ny]), nx, ny});
        }
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> h(n, vector<int>(m));
    for (auto& row : h)
        for (int& x : row) cin >> x;
    cout << trapRainWater(h) << "\n";
    return 0;
}
