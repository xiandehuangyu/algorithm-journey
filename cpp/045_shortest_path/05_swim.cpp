// n * n 的格子，每格有高度。时间 t 时水位是 t，两格的高度都不超过水位时，可以马上从一格游到另一格。从左上角游到右下角，最早是什么时间
// 对应原库：class064/Code03_SwimInRisingWater.java
// 测试链接：https://leetcode.cn/problems/swim-in-rising-water/
//
// 输入：第一行 n；接下来 n 行，每行 n 个高度（1 <= n <= 50，高度是 0 到 n*n-1，各不相同）
// 输出：最早的时间
// 样例输入：
// 3
// 0 7 2
// 5 6 1
// 4 3 8
// 样例输出：
// 8

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};

int swimInWater(vector<vector<int>>& h) {
    int n = h.size();
    vector<vector<int>> dist(n, vector<int>(n, INT_MAX));  // 最早什么时间能游到这一格
    priority_queue<array<int, 3>, vector<array<int, 3>>, greater<array<int, 3>>> pq;  // {时间, 行, 列}
    dist[0][0] = h[0][0];  // 起点自己也要被淹没，才能出发，所以不是 0
    pq.push({h[0][0], 0, 0});
    while (!pq.empty()) {
        auto [t, x, y] = pq.top();
        pq.pop();
        if (t > dist[x][y]) continue;
        if (x == n - 1 && y == n - 1) return t;
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx == n || ny < 0 || ny == n) continue;
            int nt = max(t, h[nx][ny]);  // 已经在这里了，说明这里早就淹没了。只用再等下一格也被淹没
            if (nt < dist[nx][ny]) {
                dist[nx][ny] = nt;
                pq.push({nt, nx, ny});
            }
        }
    }
    return -1;  // 走不到这里
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> h(n, vector<int>(n));
    for (auto& row : h)
        for (int& x : row) cin >> x;
    cout << swimInWater(h) << "\n";
    return 0;
}
