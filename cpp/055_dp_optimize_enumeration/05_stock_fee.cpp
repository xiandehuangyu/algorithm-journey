// 股票每天的价格。可以买卖很多次，手里最多一股，每买卖一次要交 fee 元，最多赚多少
// 对应原库：class082/Code05_Stack5.java
// 测试链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-with-transaction-fee/
//
// 输入：第一行 n fee，第二行每天的价格
// 输出：最多赚多少
// 样例输入：
// 6 2
// 1 3 2 8 4 9
// 样例输出：
// 8

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxProfit(vector<int>& prices, int fee) {
    int empty = 0;                // 手里没有股票，最多有多少钱
    int hold = -prices[0] - fee;  // 手里有一股，最多有多少钱。买的时候就把手续费交了
    for (int x : prices) {
        empty = max(empty, hold + x);       // 今天卖
        hold = max(hold, empty - x - fee);  // 今天买
    }
    return empty;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, fee;
    cin >> n >> fee;
    vector<int> prices(n);
    for (int& x : prices) cin >> x;
    cout << maxProfit(prices, fee) << "\n";
    return 0;
}
