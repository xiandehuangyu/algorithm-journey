// 网格里 1 是砖。在第一行的砖，或者和稳定的砖相邻的砖，是稳定的，其他的会马上掉落消失。
// 依次打掉一些位置（那里可能没有砖），每次打完之后，会掉落几块（不算被打掉的那块）
// 对应原库：class058/Code04_BricksFallingWhenHit.java
// 测试链接：https://leetcode.cn/problems/bricks-falling-when-hit/
//
// 输入：第一行 n m k；接下来 n 行，每行 m 个数；接下来 k 行，每行是要打的位置（行、列都从 0 开始，位置互不相同）
//       1 <= n, m <= 200，1 <= k <= 40000
// 输出：k 个数
// 样例输入：
// 3 4 2
// 1 0 0 1
// 1 1 1 0
// 0 0 1 0
// 1 1
// 1 0
// 样例输出：
// 2 0

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 把和 (i, j) 连着的 1 都变成 2（2 表示稳定的砖），返回新变了几块
int dfs(vector<vector<int>>& g, int i, int j) {
    if (i < 0 || i == (int)g.size() || j < 0 || j == (int)g[0].size() || g[i][j] != 1) return 0;
    g[i][j] = 2;
    return 1 + dfs(g, i - 1, j) + dfs(g, i + 1, j) + dfs(g, i, j - 1) + dfs(g, i, j + 1);
}

vector<int> hitBricks(vector<vector<int>>& g, vector<vector<int>>& hits) {
    int n = g.size(), m = g[0].size(), k = hits.size();
    auto stable = [&](int i, int j) { return i >= 0 && i < n && j >= 0 && j < m && g[i][j] == 2; };
    // 倒着做：先把要打的全部打掉，再从最后一次开始，一块一块补回去。
    // 减 1 而不是改成 0：原来是砖，变成 0；原来就没有砖，变成 -1。以后加 1，就能恢复成原来的样子
    for (auto& h : hits) g[h[0]][h[1]]--;
    for (int j = 0; j < m; j++) dfs(g, 0, j);
    vector<int> ans(k);
    for (int t = k - 1; t >= 0; t--) {
        int i = hits[t][0], j = hits[t][1];
        g[i][j]++;
        if (g[i][j] != 1) continue;  // 这里原来就没有砖
        // 补回来的这块自己是稳定的，才会让别的砖也变稳定
        if (i == 0 || stable(i - 1, j) || stable(i + 1, j) || stable(i, j - 1) || stable(i, j + 1))
            ans[t] = dfs(g, i, j) - 1;  // 补上它，多了几块稳定的，当时打掉它，就掉了几块。减去它自己
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<int>> g(n, vector<int>(m)), hits(k, vector<int>(2));
    for (auto& row : g)
        for (int& x : row) cin >> x;
    for (auto& h : hits) cin >> h[0] >> h[1];
    vector<int> ans = hitBricks(g, hits);
    for (int i = 0; i < k; i++) cout << ans[i] << " \n"[i + 1 == k];
    return 0;
}
