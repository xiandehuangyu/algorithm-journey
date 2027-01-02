// 股票每天的价格。最多买卖 k 次，卖了才能再买，最多赚多少
// 对应原库：class082/Code04_Stock4.java
// 测试链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-iv/
//
// 输入：第一行 n k，第二行每天的价格
// 输出：最多赚多少
// 样例输入：
// 6 2
// 3 2 6 5 0 3
// 样例输出：
// 7

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区1开始 =====
int maxProfit(int k, vector<int>& prices) {
    int n = prices.size();
    // dp[t][i]：前 i 天，最多做 t 次，最多赚多少
    vector<vector<int>> dp(k + 1, vector<int>(n));
    for (int t = 1; t <= k; t++) {
        // 最后一次在第 i 天卖，在第 j 天买：dp[t - 1][j] - prices[j] + prices[i]
        int best = -prices[0];  // 到现在为止，dp[t - 1][j] - prices[j] 最大是多少
        for (int i = 1; i < n; i++) {
            dp[t][i] = max(dp[t][i - 1], best + prices[i]);  // 第 i 天不卖，或者卖
            best = max(best, dp[t - 1][i] - prices[i]);
        }
    }
    return dp[k][n - 1];
}
// ===== 提交区1结束 =====

// ===== 提交区2开始 =====
// 只留一行。提交时把 maxProfit2 改名为 maxProfit
int maxProfit2(int k, vector<int>& prices) {
    int n = prices.size();
    if (k >= n / 2) {  // 次数多得用不完，就是不限次数
        int ans = 0;
        for (int i = 1; i < n; i++) ans += max(prices[i] - prices[i - 1], 0);
        return ans;
    }
    vector<int> dp(n);
    for (int t = 1; t <= k; t++) {
        int best = -prices[0];
        for (int i = 1; i < n; i++) {
            int old = dp[i];  // 改之前，是 t - 1 次的，更新 best 要用
            dp[i] = max(dp[i - 1], best + prices[i]);
            best = max(best, old - prices[i]);
        }
    }
    return dp[n - 1];
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> prices(n);
    for (int& x : prices) cin >> x;
    int ans = maxProfit(k, prices);
    assert(ans == maxProfit2(k, prices));  // 两种写法应该一样
    cout << ans << "\n";
    return 0;
}
