// 由 X 和 O 组成的网格，上下左右相邻的 O 连成一片。如果一片 O 没有碰到网格的边，就是被围住了，全部改成 X
// 对应原库：class058/Code02_SurroundedRegions.java
// 测试链接：https://leetcode.cn/problems/surrounded-regions/
//
// 输入：第一行 n m；接下来 n 行，每行 m 个字符（1 <= n, m <= 200）
// 输出：修改之后的网格
// 样例输入：
// 4 4
// XXXX
// XOOX
// XXOX
// XOXX
// 样例输出：
// XXXX
// XXXX
// XXXX
// XOXX

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
void dfs(vector<vector<char>>& g, int i, int j) {
    if (i < 0 || i == (int)g.size() || j < 0 || j == (int)g[0].size() || g[i][j] != 'O') return;
    g[i][j] = 'F';  // F 表示"和边连着，要保留"。不能直接改成 X，否则最后分不清哪些要保留
    dfs(g, i - 1, j);
    dfs(g, i + 1, j);
    dfs(g, i, j - 1);
    dfs(g, i, j + 1);
}

void solve(vector<vector<char>>& g) {
    int n = g.size(), m = g[0].size();
    // 反过来想：直接判断一片 O 有没有被围住很麻烦，但是没被围住的，一定碰到了边，从边出发就能全部找到
    for (int i = 0; i < n; i++) dfs(g, i, 0), dfs(g, i, m - 1);
    for (int j = 0; j < m; j++) dfs(g, 0, j), dfs(g, n - 1, j);
    for (auto& row : g)
        for (char& c : row) c = c == 'F' ? 'O' : 'X';  // 剩下的 O 都是被围住的，和原来的 X 一样，都变成 X
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<char>> g(n, vector<char>(m));
    for (auto& row : g)
        for (char& c : row) cin >> c;
    solve(g);
    for (auto& row : g) cout << string(row.begin(), row.end()) << "\n";
    return 0;
}
