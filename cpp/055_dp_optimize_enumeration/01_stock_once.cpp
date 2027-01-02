// 股票每天的价格。只能买一次、卖一次，最多赚多少。可以不买
// 对应原库：class082/Code01_Stock1.java
// 测试链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock/
//
// 输入：第一行 n，第二行每天的价格
// 输出：最多赚多少
// 样例输入：
// 6
// 7 1 5 3 6 4
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxProfit(vector<int>& prices) {
    int ans = 0, low = INT_MAX;  // low：到今天为止，最低的价格
    for (int x : prices) {
        low = min(low, x);
        ans = max(ans, x - low);  // 今天卖，买的那天当然选最便宜的
    }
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
