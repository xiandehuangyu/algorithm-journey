// 一个字符串，有多少个不同的、不是空的回文子序列（内容一样的只算一个）
// 对应原库：class077/Code06_CountDifferentPalindromicSubsequences.java
// 测试链接：https://leetcode.cn/problems/count-different-palindromic-subsequences/
//
// 输入：一个字符串
// 输出：有多少个，对 10^9 + 7 取余
// 样例输入：
// bccb
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int countPalindromicSubsequences(string s) {
    const int MOD = 1000000007;
    int n = s.size();
    // 左边、右边离得最近的一样的字母，在哪里
    vector<int> lft(n), rgt(n), last(256, -1);
    for (int i = 0; i < n; i++) {
        lft[i] = last[s[i]];
        last[s[i]] = i;
    }
    fill(last.begin(), last.end(), n);
    for (int i = n - 1; i >= 0; i--) {
        rgt[i] = last[s[i]];
        last[s[i]] = i;
    }
    // dp[l][r]：l 到 r 里有几个不同的。l > r 是空的，是 0
    vector<vector<long long>> dp(n + 1, vector<long long>(n + 1));
    for (int l = n - 1; l >= 0; l--) {
        dp[l][l] = 1;
        for (int r = l + 1; r < n; r++) {
            if (s[l] != s[r]) {
                // 两边各去掉一头，中间的多算了一遍，减掉
                dp[l][r] = dp[l + 1][r] + dp[l][r - 1] - dp[l + 1][r - 1];
            } else {
                // 两头都是 a：中间的每一个，可以直接用，也可以在两边各加一个 a
                int i = rgt[l], j = lft[r];  // 中间的第一个 a 和最后一个 a
                dp[l][r] = dp[l + 1][r - 1] * 2;
                if (i > j) dp[l][r] += 2;                   // 中间没有 a：多出来 a 和 aa
                else if (i == j) dp[l][r] += 1;             // 中间有一个 a：a 已经有了，只多出来 aa
                else dp[l][r] -= dp[i + 1][j - 1];  // 中间有两个以上：i 和 j 之间的加上两个 a，中间已经有了，重复了
            }
            dp[l][r] = (dp[l][r] % MOD + MOD) % MOD;
        }
    }
    return dp[0][n - 1];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << countPalindromicSubsequences(s) << "\n";
    return 0;
}
