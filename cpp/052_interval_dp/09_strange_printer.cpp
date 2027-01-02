// 每次可以把连续的一段涂成同一个颜色，后涂的会盖住先涂的。要涂成给定的样子，最少涂几次
// 对应原库：class077/Code02_Coloring.java
// 测试链接：https://leetcode.cn/problems/strange-printer/
//          https://www.luogu.com.cn/problem/P4170 （整个文件直接提交）
//
// 输入：一个字符串，每个字母是一种颜色
// 输出：最少涂几次
// 样例输入：
// RGBGR
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int strangePrinter(string s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n));  // dp[l][r]：把 l 到 r 涂好，最少几次
    for (int l = n - 1; l >= 0; l--) {
        dp[l][l] = 1;
        for (int r = l + 1; r < n; r++) {
            if (s[l] == s[r]) {
                dp[l][r] = dp[l][r - 1];  // 涂 l 的那一次，顺便一直涂到 r，不用多花一次
            } else {
                dp[l][r] = INT_MAX;  // 两头不一样，不可能是同一次涂的，一定可以从中间分开
                for (int m = l; m < r; m++) dp[l][r] = min(dp[l][r], dp[l][m] + dp[m + 1][r]);
            }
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
    cout << strangePrinter(s) << "\n";
    return 0;
}
