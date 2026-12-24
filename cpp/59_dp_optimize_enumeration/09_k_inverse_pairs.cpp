// 1 到 n 排成一排，正好有 k 个逆序对（前面的比后面的大）的，有几种。取余
// 对应原库：class083/Code02_KInversePairsArray.java
// 测试链接：https://leetcode.cn/problems/k-inverse-pairs-array/
//
// 输入：一行，n 和 k
// 输出：有几种，对 1000000007 取余
// 样例输入：
// 3 1
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int kInversePairs(int n, int k) {
    const int MOD = 1e9 + 7;
    vector<vector<int>> dp(n + 1, vector<int>(k + 1));  // dp[i][j]：1 到 i，正好 j 个逆序对，有几种
    dp[0][0] = 1;
    for (int i = 1; i <= n; i++) {
        // 把 i 放进去，后面有几个数，就多几个逆序对，可以多 0 到 i - 1 个
        // 所以 dp[i][j] = dp[i - 1][j] + dp[i - 1][j - 1] + ... 一共 i 个，是一个滑动的窗口
        int window = 0;
        for (int j = 0; j <= k; j++) {
            window = (window + dp[i - 1][j]) % MOD;                         // 右边进来一个
            if (j >= i) window = (window - dp[i - 1][j - i] + MOD) % MOD;  // 左边出去一个
            dp[i][j] = window;
        }
    }
    return dp[n][k];
}
// ===== 提交区结束 =====

int main() {
    int n, k;
    cin >> n >> k;
    cout << kInversePairs(n, k) << "\n";
    return 0;
}
