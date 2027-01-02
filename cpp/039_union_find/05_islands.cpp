// 由 1（陆地）和 0（水）组成的网格，上下左右相邻的陆地连成一座岛。一共有几座岛
// 对应原库：class056/Code05_NumberOfIslands.java
// 测试链接：https://leetcode.cn/problems/number-of-islands/
//
// 输入：第一行 n m；接下来 n 行，每行 m 个字符（1 <= n, m <= 300）
// 输出：几座岛
// 样例输入：
// 4 5
// 11000
// 11000
// 00100
// 00011
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int fa[90005];
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

int numIslands(vector<vector<char>>& g) {
    int n = g.size(), m = g[0].size(), sets = 0;
    auto unite = [&](int x, int y) {
        x = find(x), y = find(y);
        if (x != y) fa[x] = y, sets--;
    };
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (g[i][j] == '0') continue;
            int id = i * m + j;  // 并查集的元素是一个编号，所以把 (i, j) 变成一个数。每行有 m 个，所以乘的是 m
            fa[id] = id;
            sets++;  // 先当成一座新的岛，和旁边连上了再减掉
            // 只看左边和上面。右边和下面的格子，轮到它们时，会反过来看这一格，每一对相邻的都不会漏
            if (j > 0 && g[i][j - 1] == '1') unite(id, id - 1);
            if (i > 0 && g[i - 1][j] == '1') unite(id, id - m);
        }
    return sets;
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
    cout << numIslands(g) << "\n";
    return 0;
}
