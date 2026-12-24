// 每种草药可以采很多次。每次要花一些时间，得到一些价值。总时间是 t，最大价值是多少（完全背包模板）
// 对应原库：class074/Code03_UnboundedKnapsack.java
// 测试链接：https://www.luogu.com.cn/problem/P1616 （整个文件直接提交）
//
// 输入：第一行 t m（总时间、有几种），接下来 m 行，每行两个数：花多少时间、价值是多少
// 输出：最大价值
// 样例输入：
// 70 3
// 71 100
// 69 1
// 1 2
// 样例输出：
// 140

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t, m;
    cin >> t >> m;
    vector<long long> dp(t + 1);  // 时间最大 10^7，每次价值最大 10^4，会超过 int
    for (int i = 0; i < m; i++) {
        int cost, val;
        cin >> cost >> val;
        // 从小到大：dp[j - cost] 是已经改过的，里面可能已经选过这一种了，正好可以再选一次
        for (int j = cost; j <= t; j++) dp[j] = max(dp[j], dp[j - cost] + val);
    }
    cout << dp[t] << "\n";
    return 0;
}
