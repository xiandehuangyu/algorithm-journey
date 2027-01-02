// 股票每天的价格。可以买卖很多次，手里最多一股，最多赚多少
// 对应原库：class082/Code02_Stock2.java
// 测试链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-ii/
//
// 输入：第一行 n，第二行每天的价格
// 输出：最多赚多少
// 样例输入：
// 6
// 7 1 5 3 6 4
// 样例输出：
// 7

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxProfit(vector<int>& prices) {
    int ans = 0;
    for (int i = 1; i < (int)prices.size(); i++)
        ans += max(prices[i] - prices[i - 1], 0);  // 今天比昨天贵，就把这一段赚到
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> prices(n);
    for (int& x : prices) cin >> x;
    cout << maxProfit(prices) << "\n";
    return 0;
}
