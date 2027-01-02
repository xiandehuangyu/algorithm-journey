// 股票每天的价格。最多买卖两次，第一次卖了才能买第二次，最多赚多少
// 对应原库：class082/Code03_Stock3.java
// 测试链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-iii/
//
// 输入：第一行 n，第二行每天的价格
// 输出：最多赚多少
// 样例输入：
// 8
// 3 3 5 0 0 3 1 4
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区1开始 =====
// 写法 1：每一步都存成数组，容易看懂
int maxProfit(vector<int>& prices) {
    int n = prices.size();
    vector<int> once(n), best(n);  // once[i]：前 i 天做一次，最多赚多少
    int low = prices[0], ans = 0;
    for (int i = 1; i < n; i++) {
        low = min(low, prices[i]);
        once[i] = max(once[i - 1], prices[i] - low);
    }
    // 第二次在第 i 天卖，在第 j 天买，一共赚 once[j] - prices[j] + prices[i]
    // prices[i] 和 j 没有关系，所以只要 once[j] - prices[j] 最大的那个，不用每次都试所有的 j
    best[0] = -prices[0];
    for (int i = 1; i < n; i++) best[i] = max(best[i - 1], once[i] - prices[i]);
    for (int i = 0; i < n; i++) ans = max(ans, best[i] + prices[i]);
    return ans;
}
// ===== 提交区1结束 =====

// ===== 提交区2开始 =====
// 写法 2：每个数组都只用到上一个，换成变量。提交时把 maxProfit2 改名为 maxProfit
int maxProfit2(vector<int>& prices) {
    int low = INT_MAX, once = 0, best = INT_MIN, ans = 0;
    for (int x : prices) {
        low = min(low, x);            // 第一次最便宜在哪天买
        once = max(once, x - low);    // 做完一次，最多赚多少
        best = max(best, once - x);   // 做完一次，又买了第二次，手里最多剩多少
        ans = max(ans, best + x);     // 两次都做完
    }
    return ans;
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> prices(n);
    for (int& x : prices) cin >> x;
    int ans = maxProfit(prices);
    assert(ans == maxProfit2(prices));  // 两种写法应该一样
    cout << ans << "\n";
    return 0;
}
