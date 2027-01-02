// 两个字符串，最长的公共子序列有多长
// 对应原库：class067/Code03_LongestCommonSubsequence.java
// 测试链接：https://leetcode.cn/problems/longest-common-subsequence/
//
// 输入：两行，每行一个只有小写字母的字符串（长度 1 到 1000）
// 输出：两种写法的答案（应该一样）
// 样例输入：
// abcde
// ace
// 样例输出：
// 3 3

#include <bits/stdc++.h>
using namespace std;

// 写法 1：递推
// ===== 提交区1开始 =====
int longestCommonSubsequence(string a, string b) {
    int n = a.size(), m = b.size();
    // dp[i][j]：a 的前 i 个字符、b 的前 j 个字符，最长的公共子序列有多长。
    // 用"前几个"而不是"到第几个下标"，这样 0 就表示空的，第 0 行、第 0 列都是 0，不用特别处理
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) dp[i][j] = dp[i - 1][j - 1] + 1;  // 前 i 个里的最后一个，下标是 i - 1
            else dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    return dp[n][m];
}
// ===== 提交区1结束 =====

// 写法 2：只留一行。提交时改名为 longestCommonSubsequence
// ===== 提交区2开始 =====
int longestCommonSubsequence2(string a, string b) {
    if (a.size() < b.size()) swap(a, b);  // 让短的当列，数组更小
    int n = a.size(), m = b.size();
    vector<int> dp(m + 1);
    for (int i = 1; i <= n; i++) {
        int leftUp = 0;  // 左上角那格，也就是上一行的 dp[j - 1]。它在算 dp[j - 1] 的时候被改掉了，所以要提前存下来
        for (int j = 1; j <= m; j++) {
            int up = dp[j];  // 上一行的 dp[j]，对下一个 j 来说，就是左上角
            if (a[i - 1] == b[j - 1]) dp[j] = leftUp + 1;
            else dp[j] = max(dp[j], dp[j - 1]);
            leftUp = up;
        }
    }
    return dp[m];
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string a, b;
    cin >> a >> b;
    cout << longestCommonSubsequence(a, b) << " " << longestCommonSubsequence2(a, b) << "\n";
    return 0;
}
