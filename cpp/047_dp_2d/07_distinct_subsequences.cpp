// 字符串 s 的所有子序列里，有多少个等于 t。选的位置不同，就算不同的
// 对应原库：class068/Code01_DistinctSubsequences.java
// 测试链接：https://leetcode.cn/problems/distinct-subsequences/
//
// 输入：两行，第一行 s，第二行 t（长度 1 到 1000，答案不超过 int）
// 输出：两种写法的答案（应该一样）
// 样例输入：
// rabbbit
// rabbit
// 样例输出：
// 3 3

#include <bits/stdc++.h>
using namespace std;

// 写法 1：递推
// ===== 提交区1开始 =====
int numDistinct(string s, string t) {
    int n = s.size(), m = t.size();
    // dp[i][j]：s 的前 i 个字符，有多少个子序列等于 t 的前 j 个字符。
    // 题目只保证最后的答案不超过 int，中间的格子可能会超过。int 溢出，在 C++ 里是错误（Java 不会报错），
    // 所以用 unsigned，它溢出时相当于对 2^32 取余，只做加法，最后的结果还是对的
    vector<vector<unsigned>> dp(n + 1, vector<unsigned>(m + 1));
    for (int i = 0; i <= n; i++) dp[i][0] = 1;  // t 是空的，一个都不选，是 1 种
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            dp[i][j] = dp[i - 1][j];                                 // 不用 s 的最后一个字符
            if (s[i - 1] == t[j - 1]) dp[i][j] += dp[i - 1][j - 1];  // 用它，去配 t 的最后一个字符
        }
    return dp[n][m];
}
// ===== 提交区1结束 =====

// 写法 2：只留一行。提交时改名为 numDistinct
// ===== 提交区2开始 =====
int numDistinct2(string s, string t) {
    int m = t.size();
    vector<unsigned> dp(m + 1);
    dp[0] = 1;
    for (char c : s)
        // 用到的是上一行的 dp[j - 1]。j 从大到小，改 dp[j] 的时候，dp[j - 1] 还没有改，正好是上一行的
        for (int j = m; j >= 1; j--)
            if (c == t[j - 1]) dp[j] += dp[j - 1];
    return dp[m];
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, t;
    cin >> s >> t;
    cout << numDistinct(s, t) << " " << numDistinct2(s, t) << "\n";
    return 0;
}
