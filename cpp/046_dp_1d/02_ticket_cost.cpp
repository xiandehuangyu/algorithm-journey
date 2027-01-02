// 一年里有 n 天要坐火车。有三种票：管 1 天、管 7 天、管 30 天，价格不同。所有要坐车的日子都有票，最少花多少钱
// 对应原库：class066/Code02_MinimumCostForTickets.java
// 测试链接：https://leetcode.cn/problems/minimum-cost-for-tickets/
//
// 输入：第一行 n；第二行 n 个整数，要坐车的日子，从小到大（1 <= n <= 365，日子在 1 到 365 之间）；第三行三个整数，三种票的价格
// 输出：两种写法的答案（应该一样）
// 样例输入：
// 6
// 1 4 6 7 8 20
// 2 7 15
// 样例输出：
// 11 11

#include <bits/stdc++.h>
using namespace std;

// 写法 1：记忆化搜索
// ===== 提交区1开始 =====
int len[3] = {1, 7, 30};
int memo[370];

// 从第 i 个要坐车的日子开始，到最后，最少花多少钱
int f(vector<int>& days, vector<int>& costs, int i) {
    int n = days.size();
    if (i == n) return 0;  // 后面没有要坐车的日子了
    if (memo[i] != -1) return memo[i];
    int ans = INT_MAX;
    // 第 i 天必须有票，三种都试一遍。j 不用每次从头找：管得更久的票，j 只会更往后
    for (int k = 0, j = i; k < 3; k++) {
        while (j < n && days[j] < days[i] + len[k]) j++;  // j 是这张票管不到的第一天
        ans = min(ans, costs[k] + f(days, costs, j));
    }
    return memo[i] = ans;
}

int mincostTickets(vector<int>& days, vector<int>& costs) {
    memset(memo, -1, sizeof memo);  // 每组数据都要清空，否则会用到上一组的答案
    return f(days, costs, 0);
}
// ===== 提交区1结束 =====

// 写法 2：递推。f(i) 只用到比 i 大的 j，所以从后往前填。提交时改名为 mincostTickets
// ===== 提交区2开始 =====
int mincostTickets2(vector<int>& days, vector<int>& costs) {
    int n = days.size(), len[3] = {1, 7, 30};
    vector<int> dp(n + 1, INT_MAX);
    dp[n] = 0;  // 就是递归里的 if (i == n) return 0
    for (int i = n - 1; i >= 0; i--)
        for (int k = 0, j = i; k < 3; k++) {
            while (j < n && days[j] < days[i] + len[k]) j++;
            dp[i] = min(dp[i], costs[k] + dp[j]);
        }
    return dp[0];
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> days(n), costs(3);
    for (int& x : days) cin >> x;
    for (int& x : costs) cin >> x;
    cout << mincostTickets(days, costs) << " " << mincostTickets2(days, costs) << "\n";
    return 0;
}
