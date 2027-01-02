// n * m 的格子：. 空地，# 墙，@ 起点，小写字母是钥匙，大写字母是锁，有对应的钥匙才能走进去。
// 每步走一格，最少走几步能拿到所有的钥匙？拿不全返回 -1
// 对应原库：class064/Code04_ShortestPathToGetAllKeys.java
// 测试链接：https://leetcode.cn/problems/shortest-path-to-get-all-keys/
//
// 输入：第一行 n m；接下来 n 行，每行一个长度为 m 的字符串（1 <= n, m <= 30，钥匙有 1 到 6 把，从 a 开始连续）
// 输出：最少几步
// 样例输入：
// 3 5
// @.a..
// ###.#
// b.A.B
// 样例输出：
// 8

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};

int shortestPathAllKeys(vector<string>& g) {
    int n = g.size(), m = g[0].size(), all = 0;
    // dist[x][y][keys]：走到 (x, y)，手里有 keys 这些钥匙，最少几步。
    // 同一格，手里的钥匙不同，后面能走的路就不同，所以要当成不同的点
    vector<vector<vector<int>>> dist(n, vector<vector<int>>(m, vector<int>(64, -1)));
    queue<array<int, 3>> q;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (g[i][j] == '@') dist[i][j][0] = 0, q.push({i, j, 0});
            if (islower(g[i][j])) all |= 1 << (g[i][j] - 'a');  // 第几位是 1，就表示有第几把钥匙
        }
    // 每一步的长度都是 1，用普通的 BFS 就行，不需要堆
    while (!q.empty()) {
        auto [x, y, keys] = q.front();
        q.pop();
        if (keys == all) return dist[x][y][keys];
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k], nk = keys;
            if (nx < 0 || nx == n || ny < 0 || ny == m || g[nx][ny] == '#') continue;
            char c = g[nx][ny];
            if (isupper(c) && !(keys >> (c - 'A') & 1)) continue;  // 没有这把锁的钥匙
            if (islower(c)) nk |= 1 << (c - 'a');                  // 用"或"，已经有这把钥匙时也不会出错
            if (dist[nx][ny][nk] != -1) continue;
            dist[nx][ny][nk] = dist[x][y][keys] + 1;
            q.push({nx, ny, nk});
        }
    }
    return -1;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<string> g(n);
    for (string& s : g) cin >> s;
    cout << shortestPathAllKeys(g) << "\n";
    return 0;
}
