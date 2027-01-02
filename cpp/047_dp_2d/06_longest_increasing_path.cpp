// n * m 的格子，每格有一个数。从任意一格出发，每次走到上下左右相邻的、更大的数，最多能经过多少格
// 对应原库：class067/Code06_LongestIncreasingPath.java
// 测试链接：https://leetcode.cn/problems/longest-increasing-path-in-a-matrix/
//
// 输入：第一行 n m；接下来 n 行，每行 m 个数（1 <= n, m <= 200，每个数 0 到 2^31 - 1）
// 输出：最多能经过多少格
// 样例输入：
// 3 3
// 9 9 4
// 6 6 8
// 2 1 1
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
int memo[205][205];  // 0 表示没有算过。至少能经过自己这一格，所以真正的答案不会是 0

// 从 (i, j) 出发，最多能经过多少格。
// 不用记哪些格子走过了：数一直在变大，不可能走回来。所以答案只由 i 和 j 决定，可以记下来
int f(vector<vector<int>>& g, int i, int j) {
    if (memo[i][j]) return memo[i][j];
    int nxt = 0;
    for (int k = 0; k < 4; k++) {
        int x = i + dx[k], y = j + dy[k];
        if (x < 0 || x == (int)g.size() || y < 0 || y == (int)g[0].size()) continue;
        if (g[x][y] > g[i][j]) nxt = max(nxt, f(g, x, y));
    }
    return memo[i][j] = nxt + 1;
}

int longestIncreasingPath(vector<vector<int>>& g) {
    memset(memo, 0, sizeof memo);
    int ans = 0;
    for (int i = 0; i < (int)g.size(); i++)
        for (int j = 0; j < (int)g[0].size(); j++) ans = max(ans, f(g, i, j));
    return ans;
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
    cout << longestIncreasingPath(g) << "\n";
    return 0;
}
