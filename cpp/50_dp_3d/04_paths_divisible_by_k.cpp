// 从左上角走到右下角，每步只能往下或者往右。路上所有的数加起来，能被 k 整除的路有多少条
// 对应原库：class069/Code04_PathsDivisibleByK.java
// 测试链接：https://leetcode.cn/problems/paths-in-matrix-whose-sum-is-divisible-by-k/
//
// 输入：第一行 n m k，接下来 n 行，每行 m 个数
// 输出：两种写法的答案（应该一样），对 1000000007 取余
// 样例输入：
// 3 3 3
// 5 2 4
// 3 0 5
// 0 7 2
// 样例输出：
// 2 2

#include <bits/stdc++.h>
using namespace std;

// 写法 1：完整的三维表
// ===== 提交区1开始 =====
int numberOfPaths(vector<vector<int>>& grid, int k) {
    const int MOD = 1000000007;
    int n = grid.size(), m = grid[0].size();
    // dp[i][j][r]：从左上角走到 (i, j)，和（包括这一格）除以 k 余 r 的路，有几条
    vector<vector<vector<int>>> dp(n, vector<vector<int>>(m, vector<int>(k)));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (i == 0 && j == 0) {
                dp[0][0][grid[0][0] % k] = 1;
                continue;
            }
            for (int r = 0; r < k; r++) {
                int ways = 0;  // 走到上面或者左边，余 r 的路
                if (i > 0) ways += dp[i - 1][j][r];
                if (j > 0) ways += dp[i][j - 1][r];
                dp[i][j][(r + grid[i][j]) % k] = ways % MOD;  // 加上这一格以后，余数是多少，就放到哪里
            }
        }
    return dp[n - 1][m - 1][0];
}
// ===== 提交区1结束 =====

// 写法 2：只留一行。提交时把 numberOfPaths2 改名为 numberOfPaths
// ===== 提交区2开始 =====
int numberOfPaths2(vector<vector<int>>& grid, int k) {
    const int MOD = 1000000007;
    int n = grid.size(), m = grid[0].size();
    vector<vector<int>> dp(m, vector<int>(k));
    vector<int> cur(k);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (i == 0 && j == 0) {
                dp[0][grid[0][0] % k] = 1;
                continue;
            }
            // 此时 dp[j] 是上面那一格，dp[j - 1] 是左边那一格。
            // 余数的位置会打乱，不能直接改 dp[j]，先算到 cur 里，再换过去
            for (int r = 0; r < k; r++) cur[(r + grid[i][j]) % k] = (dp[j][r] + (j > 0 ? dp[j - 1][r] : 0)) % MOD;
            dp[j] = cur;
        }
    return dp[m - 1][0];
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<int>> grid(n, vector<int>(m));
    for (auto& row : grid)
        for (int& x : row) cin >> x;
    cout << numberOfPaths(grid, k) << " " << numberOfPaths2(grid, k) << "\n";
    return 0;
}
