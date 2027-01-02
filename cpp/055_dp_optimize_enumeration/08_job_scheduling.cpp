// 每份工作有开始时间、结束时间、报酬。时间不能重叠（一份刚结束，另一份可以马上开始），最多赚多少
// 对应原库：class083/Code01_MaximumProfitInJobScheduling.java
// 测试链接：https://leetcode.cn/problems/maximum-profit-in-job-scheduling/
//
// 输入：第一行 n，接下来 n 行，每行是开始、结束、报酬
// 输出：最多赚多少
// 样例输入：
// 4
// 1 3 50
// 2 4 10
// 3 5 40
// 3 6 70
// 样例输出：
// 120

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
    int n = startTime.size();
    vector<array<int, 3>> a(n);  // 结束、开始、报酬。结束放在第一个，直接排序
    for (int i = 0; i < n; i++) a[i] = {endTime[i], startTime[i], profit[i]};
    sort(a.begin(), a.end());
    vector<int> dp(n + 1);  // dp[i]：只看前 i 份，最多赚多少
    for (int i = 0; i < n; i++) {
        auto [end, start, money] = a[i];
        // 要做这一份，前面能做的，是结束时间 <= start 的。它们排在最前面，二分找有几份
        int j = upper_bound(a.begin(), a.begin() + i, array<int, 3>{start, INT_MAX, INT_MAX}) - a.begin();
        dp[i + 1] = max(dp[i], dp[j] + money);  // 不做，或者做
    }
    return dp[n];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> s(n), e(n), p(n);
    for (int i = 0; i < n; i++) cin >> s[i] >> e[i] >> p[i];
    cout << jobScheduling(s, e, p) << "\n";
    return 0;
}
