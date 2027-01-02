// n * m 的格子，每格有高度。从左上角走到右下角，一条路的体力值是相邻两格高度差的最大值。最少要多少体力
// 对应原库：class064/Code02_PathWithMinimumEffort.java
// 测试链接：https://leetcode.cn/problems/path-with-minimum-effort/
//
// 输入：第一行 n m；接下来 n 行，每行 m 个高度（1 <= n, m <= 100，1 <= 高度 <= 10^6）
// 输出：最少的体力值
// 样例输入：
// 3 3
// 1 2 2
// 3 8 2
// 5 3 5
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};

int minimumEffortPath(vector<vector<int>>& h) {
    int n = h.size(), m = h[0].size();
    vector<vector<int>> dist(n, vector<int>(m, INT_MAX));  // 走到每一格，最少要多少体力
    priority_queue<array<int, 3>, vector<array<int, 3>>, greater<array<int, 3>>> pq;  // {体力, 行, 列}
    dist[0][0] = 0;
    pq.push({0, 0, 0});
    while (!pq.empty()) {
        auto [d, x, y] = pq.top();
        pq.pop();
        if (d > dist[x][y]) continue;
        if (x == n - 1 && y == m - 1) return d;  // 取出来时，答案就确定了，不用等堆空
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx == n || ny < 0 || ny == m) continue;
            // 只有这一行和模板不一样：不是把长度加起来，而是取最大的。
            // 能这样改，是因为取最大值和加上非负数一样，路变长以后，只会变大或者不变，不会变小
            int nd = max(d, abs(h[x][y] - h[nx][ny]));
            if (nd < dist[nx][ny]) {
                dist[nx][ny] = nd;
                pq.push({nd, nx, ny});
            }
        }
    }
    return -1;  // 走不到这里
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
    cout << minimumEffortPath(h) << "\n";
    return 0;
}
