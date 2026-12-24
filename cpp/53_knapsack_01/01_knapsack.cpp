// 每株草药要花一些时间去采，有一个价值。总时间是 t，最多能采到多少价值（01 背包模板）
// 对应原库：class073/Code01_01Knapsack.java
// 测试链接：https://www.luogu.com.cn/problem/P1048 （整个文件直接提交）
//
// 输入：第一行 t m（总时间、有几株），接下来 m 行，每行两个数：花多少时间、价值是多少
// 输出：最大的总价值
// 样例输入：
// 70 3
// 71 100
// 69 1
// 1 2
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

int t, m;
int cost[105], val[105];

// 写法 1：完整的表，用来看懂
int knapsack2D() {
    vector<vector<int>> dp(m + 1, vector<int>(t + 1));  // dp[i][j]：前 i 个里选，总花费不超过 j，最大价值
    for (int i = 1; i <= m; i++)
        for (int j = 0; j <= t; j++) {
            dp[i][j] = dp[i - 1][j];                                                       // 不选第 i 个
            if (j >= cost[i]) dp[i][j] = max(dp[i][j], dp[i - 1][j - cost[i]] + val[i]);  // 选
        }
    return dp[m][t];
}

// 写法 2：只留一行，平时都这样写
int knapsack() {
    vector<int> dp(t + 1);
    for (int i = 1; i <= m; i++)
        // 从大到小：用到的 dp[j - cost[i]] 还没有改，是上一行的，也就是还没有选过第 i 个
        for (int j = t; j >= cost[i]; j--) dp[j] = max(dp[j], dp[j - cost[i]] + val[i]);
    return dp[t];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> t >> m;
    for (int i = 1; i <= m; i++) cin >> cost[i] >> val[i];
    int ans = knapsack();
    assert(ans == knapsack2D());  // 两种写法应该一样
    cout << ans << "\n";
    return 0;
}
