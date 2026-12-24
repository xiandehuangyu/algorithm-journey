// 股票每天的价格。可以买卖很多次，手里最多一股，卖了以后要隔一天才能再买，最多赚多少
// 对应原库：class082/Code06_Stack6.java
// 测试链接：https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-with-cooldown/
//
// 输入：第一行 n，第二行每天的价格
// 输出：最多赚多少
// 样例输入：
// 5
// 1 2 3 0 2
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxProfit(vector<int>& prices) {
    int hold = INT_MIN / 2;   // 手里有一股，最多有多少钱
    int empty = 0, last = 0;  // 手里没有：到昨天为止、到前天为止，最多有多少钱
    for (int x : prices) {
        int now = max(empty, hold + x);  // 今天卖
        hold = max(hold, last - x);      // 今天买，昨天不能卖，所以用前天的
        last = empty;
        empty = now;
    }
    return empty;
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
