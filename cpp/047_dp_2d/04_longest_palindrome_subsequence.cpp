// 一个字符串，最长的回文子序列有多长
// 对应原库：class067/Code04_LongestPalindromicSubsequence.java
// 测试链接：https://leetcode.cn/problems/longest-palindromic-subsequence/
//
// 输入：一行，一个只有小写字母的字符串（长度 1 到 1000）
// 输出：两种写法的答案（应该一样）
// 样例输入：
// bbbab
// 样例输出：
// 4 4

#include <bits/stdc++.h>
using namespace std;

// 写法 1：递推
// ===== 提交区1开始 =====
int longestPalindromeSubseq(string s) {
    int n = s.size();
    // dp[l][r]：从 l 到 r 这一段，最长的回文子序列有多长。l > r 的格子没有字符，一直是 0
    vector<vector<int>> dp(n, vector<int>(n));
    // (l, r) 用到下一行的 l + 1，所以 l 从大到小；用到左边的 r - 1，所以 r 从小到大
    for (int l = n - 1; l >= 0; l--) {
        dp[l][l] = 1;
        for (int r = l + 1; r < n; r++) {
            // 只有两个字符时，dp[l + 1][r - 1] 是 l > r 的格子，正好是 0，加 2 是对的，不用单独写
            if (s[l] == s[r]) dp[l][r] = dp[l + 1][r - 1] + 2;
            else dp[l][r] = max(dp[l + 1][r], dp[l][r - 1]);
        }
    }
    return dp[0][n - 1];
}
// ===== 提交区1结束 =====

// 写法 2：只留一行。提交时改名为 longestPalindromeSubseq
// ===== 提交区2开始 =====
int longestPalindromeSubseq2(string s) {
    int n = s.size();
    vector<int> dp(n);
    for (int l = n - 1; l >= 0; l--) {
        dp[l] = 1;
        int leftDown = 0;  // 左下角那格，也就是下一行的 dp[r - 1]。r = l + 1 时是 l > r 的格子，所以从 0 开始
        for (int r = l + 1; r < n; r++) {
            int down = dp[r];  // 下一行的 dp[r]，对下一个 r 来说，就是左下角
            if (s[l] == s[r]) dp[r] = leftDown + 2;
            else dp[r] = max(dp[r], dp[r - 1]);
            leftDown = down;
        }
    }
    return dp[n - 1];
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << longestPalindromeSubseq(s) << " " << longestPalindromeSubseq2(s) << "\n";
    return 0;
}
