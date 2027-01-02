// 预算是 x 元，每个游戏有原价 a、现价 b、快乐值 w。只要 总优惠 >= 超出预算的钱，就不觉得吃亏。最多能得到多少快乐
// 对应原库：class073/Code02_BuyGoodsHaveDiscount.java
// 测试链接：https://leetcode.cn/problems/tJau2o/ （这道题要自己处理输入输出，整个文件直接提交）
//
// 输入：第一行 n x，接下来 n 行，每行三个数 a b w
// 输出：最大的快乐值
// 样例输入：
// 4 100
// 100 73 60
// 100 89 35
// 30 21 30
// 10 8 10
// 样例输出：
// 100

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, x;
    cin >> n >> x;
    long long ans = 0;  // 快乐值最大 10^9，500 个加起来会超过 int
    vector<pair<int, int>> items;
    // 条件：现价的和 - x <= 优惠的和，也就是 (b - (a - b)) 的和 <= x。
    // 所以每个游戏真正的花费，是 2b - a
    for (int i = 0; i < n; i++) {
        int a, b, w;
        cin >> a >> b >> w;
        int cost = 2 * b - a;
        if (cost <= 0) {  // 不花钱，还能让预算变多：一定买
            x -= cost;
            ans += w;
        } else {
            items.push_back({cost, w});
        }
    }
    // 剩下的，就是普通的 01 背包。必须等 x 全部加完，才能开始
    vector<long long> dp(x + 1);
    for (auto [cost, w] : items)
        for (int j = x; j >= cost; j--) dp[j] = max(dp[j], dp[j - cost] + w);
    cout << ans + dp[x] << "\n";
    return 0;
}
