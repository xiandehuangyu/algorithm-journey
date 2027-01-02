// 给一些由 0 和 1 组成的字符串，从里面选一些，一共最多用 m 个 0、n 个 1，最多能选多少个
// 对应原库：class069/Code01_OnesAndZeroes.java
// 测试链接：https://leetcode.cn/problems/ones-and-zeroes/
//
// 输入：第一行 c m n（c 个字符串），接下来 c 行，每行一个字符串
// 输出：两种写法的答案（应该一样）
// 样例输入：
// 5 5 3
// 10
// 0001
// 111001
// 1
// 0
// 样例输出：
// 4 4

#include <bits/stdc++.h>
using namespace std;

// 写法 1：完整的三维表
// ===== 提交区1开始 =====
int findMaxForm(vector<string>& strs, int m, int n) {
    int c = strs.size();
    // dp[i][j][k]：前 i 个字符串，最多用 j 个 0、k 个 1，最多选几个。第 0 层没有字符串，都是 0
    vector<vector<vector<int>>> dp(c + 1, vector<vector<int>>(m + 1, vector<int>(n + 1)));
    for (int i = 1; i <= c; i++) {
        int zero = count(strs[i - 1].begin(), strs[i - 1].end(), '0');
        int one = strs[i - 1].size() - zero;
        for (int j = 0; j <= m; j++)
            for (int k = 0; k <= n; k++) {
                dp[i][j][k] = dp[i - 1][j][k];  // 不选它
                if (j >= zero && k >= one) dp[i][j][k] = max(dp[i][j][k], dp[i - 1][j - zero][k - one] + 1);  // 选它
            }
    }
    return dp[c][m][n];
}
// ===== 提交区1结束 =====

// 写法 2：第 i 层只用到第 i - 1 层，去掉第一维。提交时把 findMaxForm2 改名为 findMaxForm
// ===== 提交区2开始 =====
int findMaxForm2(vector<string>& strs, int m, int n) {
    vector<vector<int>> dp(m + 1, vector<int>(n + 1));
    for (string& s : strs) {
        int zero = count(s.begin(), s.end(), '0');
        int one = s.size() - zero;
        // 用到的是 j、k 更小的格子，而且要上一层的，所以从大到小，用的时候它还没有被改。
        // 从小到大的话，同一个字符串会被选好几次
        for (int j = m; j >= zero; j--)
            for (int k = n; k >= one; k--) dp[j][k] = max(dp[j][k], dp[j - zero][k - one] + 1);
    }
    return dp[m][n];
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int c, m, n;
    cin >> c >> m >> n;
    vector<string> strs(c);
    for (string& s : strs) cin >> s;
    cout << findMaxForm(strs, m, n) << " " << findMaxForm2(strs, m, n) << "\n";
    return 0;
}
