// 由 1（陆地）和 0（水）组成的网格，上下左右相邻的陆地连成一座岛。一共有几座岛
// 对应原库：class058/Code01_NumberOfIslands.java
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
// 从 (i, j) 出发，把连在一起的陆地全部淹掉
void dfs(vector<vector<char>>& g, int i, int j) {
    // 先进来，再检查该不该来。这样下面四行就不用各写一遍判断。越界的判断必须写在 g[i][j] 前面
    if (i < 0 || i == (int)g.size() || j < 0 || j == (int)g[0].size() || g[i][j] != '1') return;
    g[i][j] = '0';  // 必须在往外走之前改掉，否则邻居又会走回来，永远停不下来。改了以后也不用改回去
    dfs(g, i - 1, j);
    dfs(g, i + 1, j);
    dfs(g, i, j - 1);
    dfs(g, i, j + 1);
}

int numIslands(vector<vector<char>>& g) {
    int n = g.size(), m = g[0].size(), ans = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (g[i][j] == '1') {  // 还是 1，说明以前没有哪座岛淹到过它，这是一座新的岛
                ans++;
                dfs(g, i, j);
            }
    return ans;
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
