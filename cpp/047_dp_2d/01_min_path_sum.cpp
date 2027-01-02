// n * m 的格子，每格有一个不是负数的数。从左上角走到右下角，每次只能往右或者往下，经过的数加起来最小是多少
// 对应原库：class067/Code01_MinimumPathSum.java
// 测试链接：https://leetcode.cn/problems/minimum-path-sum/
//
// 输入：第一行 n m；接下来 n 行，每行 m 个数（1 <= n, m <= 200，每个数 0 到 200）
// 输出：三种写法的答案（应该都一样）
// 样例输入：
// 3 3
// 1 3 1
// 1 5 1
// 4 2 1
// 样例输出：
// 7 7 7

#include <bits/stdc++.h>
using namespace std;

// 写法 1：记忆化搜索
// ===== 提交区1开始 =====
int memo[205][205];

// 从左上角走到 (i, j)，最小的和
int f(vector<vector<int>>& g, int i, int j) {
    if (i < 0 || j < 0) return INT_MAX;  // 走到外面去了。返回无穷大，取最小值的时候就不会选它
    if (i == 0 && j == 0) return g[0][0];
    if (memo[i][j] != -1) return memo[i][j];
    // 不是起点，上面和左边至少有一个在里面，所以 min 不会是无穷大，加上 g[i][j] 不会溢出
    return memo[i][j] = min(f(g, i - 1, j), f(g, i, j - 1)) + g[i][j];
}

int minPathSum(vector<vector<int>>& g) {
    memset(memo, -1, sizeof memo);
    return f(g, g.size() - 1, g[0].size() - 1);
}
// ===== 提交区1结束 =====

// 写法 2：递推。(i, j) 用到上面和左边，所以从上到下、从左到右填。提交时改名为 minPathSum
// ===== 提交区2开始 =====
int minPathSum2(vector<vector<int>>& g) {
    int n = g.size(), m = g[0].size();
    vector<vector<int>> dp(n, vector<int>(m));
    dp[0][0] = g[0][0];
    for (int i = 1; i < n; i++) dp[i][0] = dp[i - 1][0] + g[i][0];  // 第 0 列，只能从上面来
    for (int j = 1; j < m; j++) dp[0][j] = dp[0][j - 1] + g[0][j];  // 第 0 行，只能从左边来
    for (int i = 1; i < n; i++)
        for (int j = 1; j < m; j++) dp[i][j] = min(dp[i - 1][j], dp[i][j - 1]) + g[i][j];
    return dp[n - 1][m - 1];
}
// ===== 提交区2结束 =====

// 写法 3：只留一行。算第 i 行，只用到第 i - 1 行。提交时改名为 minPathSum
// ===== 提交区3开始 =====
int minPathSum3(vector<vector<int>>& g) {
    int n = g.size(), m = g[0].size();
    vector<int> dp(m);
    dp[0] = g[0][0];
    for (int j = 1; j < m; j++) dp[j] = dp[j - 1] + g[0][j];
    for (int i = 1; i < n; i++) {
        dp[0] += g[i][0];
        // 等号右边的 dp[j] 还没有改，是上一行的，也就是上面那格；dp[j - 1] 刚刚改过，是这一行的，也就是左边那格
        for (int j = 1; j < m; j++) dp[j] = min(dp[j], dp[j - 1]) + g[i][j];
    }
    return dp[m - 1];
}
// ===== 提交区3结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n, vector<int>(m));
    for (auto& row : g)
        for (int& x : row) cin >> x;
    cout << minPathSum(g) << " " << minPathSum2(g) << " " << minPathSum3(g) << "\n";
    return 0;
}
