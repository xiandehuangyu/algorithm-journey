// p 里的 '?' 可以当任意一个字符，'*' 可以当任意一串字符（可以是空的）。p 能不能正好变成 s
// 对应原库：class074/Code05_WildcardMatching.java
// 测试链接：https://leetcode.cn/problems/wildcard-matching/
//
// 输入：第一行 s，第二行 p
// 输出：能输出 true，不能输出 false
// 样例输入：
// adceb
// *a*b
// 样例输出：
// true

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
bool isMatch(string s, string p) {
    int n = s.size(), m = p.size();
    // dp[i][j]：s 的前 i 个，和 p 的前 j 个，能不能配上
    vector<vector<char>> dp(n + 1, vector<char>(m + 1));
    dp[0][0] = true;
    for (int i = 0; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            if (p[j - 1] != '*') {
                dp[i][j] = i >= 1 && (s[i - 1] == p[j - 1] || p[j - 1] == '?') && dp[i - 1][j - 1];
            } else {
                dp[i][j] = dp[i][j - 1] ||               // * 当空的
                           (i >= 1 && dp[i - 1][j]);  // * 吃掉 s 的最后一个，自己还留着
            }
        }
    return dp[n][m];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, p;
    cin >> s >> p;
    cout << (isMatch(s, p) ? "true" : "false") << "\n";
    return 0;
}
