// 物品分成很多组，每组最多选一个。总重量不超过 m，最大价值是多少（分组背包模板）
// 对应原库：class074/Code01_PartitionedKnapsack.java
// 测试链接：https://www.luogu.com.cn/problem/P1757 （整个文件直接提交）
//
// 输入：第一行 m n（容量、物品数），接下来 n 行，每行三个数：重量、价值、在第几组
// 输出：最大价值
// 样例输入：
// 45 3
// 10 10 1
// 10 5 1
// 50 400 2
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    cin >> m >> n;
    map<int, vector<pair<int, int>>> groups;  // 组号 → 这一组的物品（重量、价值）
    for (int i = 0; i < n; i++) {
        int w, v, g;
        cin >> w >> v >> g;
        groups[g].push_back({w, v});
    }
    vector<int> dp(m + 1);
    for (auto& [id, items] : groups)
        // 容量在外面，物品在里面：同一个容量，这一组的几个物品互相比，只会选一个
        for (int j = m; j >= 0; j--)
            for (auto [w, v] : items)
                if (j >= w) dp[j] = max(dp[j], dp[j - w] + v);
    cout << dp[m] << "\n";
    return 0;
}
