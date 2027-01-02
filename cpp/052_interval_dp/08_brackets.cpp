// 一个由 ( ) [ ] 组成的字符串，最少插入几个括号，才能全部正确配对
// 对应原库：class077/Code01_MinimumInsertionsToMatch.java
// 测试链接：https://www.nowcoder.com/practice/e391767d80d942d29e6095a935a5b96b （整个文件直接提交）
//
// 输入：一个字符串
// 输出：最少插入几个
// 样例输入：
// ([[])
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    int n = s.size();
    // dp[l][r]：让 l 到 r 配好，最少插入几个。l > r 是空的，是 0
    vector<vector<int>> dp(n, vector<int>(n));
    for (int l = n - 1; l >= 0; l--) {
        dp[l][l] = 1;  // 只有一个，要给它配一个
        for (int r = l + 1; r < n; r++) {
            dp[l][r] = INT_MAX;
            // 可能 1：两头正好是一对，只管中间
            if ((s[l] == '(' && s[r] == ')') || (s[l] == '[' && s[r] == ']')) dp[l][r] = dp[l + 1][r - 1];
            // 可能 2：分成左右两部分，各管各的
            for (int m = l; m < r; m++) dp[l][r] = min(dp[l][r], dp[l][m] + dp[m + 1][r]);
        }
    }
    cout << dp[0][n - 1] << "\n";
    return 0;
}
