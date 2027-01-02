// 可以在字符串的任意位置插入任意字符，最少插入几个，才能变成回文串
// 对应原库：class076/Code01_MinimumInsertionToPalindrome.java
// 测试链接：https://leetcode.cn/problems/minimum-insertion-steps-to-make-a-string-palindrome/
//
// 输入：一个字符串
// 输出：最少插入几个
// 样例输入：
// mbadm
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minInsertions(string s) {
    int n = s.size();
    // dp[l][r]：把 l 到 r 这一段变成回文，最少插入几个。只有一个字符，或者是空的，都是 0
    vector<vector<int>> dp(n, vector<int>(n));
    // 大的区间要用小的，所以 l 从大到小，r 从小到大
    for (int l = n - 2; l >= 0; l--)
        for (int r = l + 1; r < n; r++) {
            if (s[l] == s[r]) dp[l][r] = dp[l + 1][r - 1];            // 两头一样，只管中间
            else dp[l][r] = min(dp[l + 1][r], dp[l][r - 1]) + 1;  // 在另一边补一个 s[l]，或者补一个 s[r]
        }
    return dp[0][n - 1];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << minInsertions(s) << "\n";
    return 0;
}
