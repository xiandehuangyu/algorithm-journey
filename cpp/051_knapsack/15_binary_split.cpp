// 每种宝物有价值、重量和件数。背包最多装 t，最大价值是多少（多重背包，二进制分组，最常用）
// 对应原库：class075/Code02_BoundedKnapsackWithBinarySplitting.java
// 测试链接：https://www.luogu.com.cn/problem/P1776 （整个文件直接提交）
//
// 输入：第一行 n t（几种、能装多重），接下来 n 行，每行三个数：价值、重量、件数
// 输出：最大价值
// 样例输入：
// 4 20
// 3 9 3
// 5 9 1
// 9 4 2
// 8 1 3
// 样例输出：
// 47

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, t;
    cin >> n >> t;
    vector<pair<int, int>> items;  // 打包以后的物品：重量、价值
    for (int i = 0; i < n; i++) {
        int v, w, c;
        cin >> v >> w >> c;
        // 按 1 件、2 件、4 件……打包，剩下不够的，再打成一包。这些包能凑出 0 到 c 的每一个数，也不会超过 c
        for (int k = 1; k <= c; k *= 2) {
            items.push_back({k * w, k * v});
            c -= k;
        }
        if (c > 0) items.push_back({c * w, c * v});
    }
    vector<int> dp(t + 1);  // 每一包要么拿要么不拿：01 背包
    for (auto [w, v] : items)
        for (int j = t; j >= w; j--) dp[j] = max(dp[j], dp[j - w] + v);
    cout << dp[t] << "\n";
    return 0;
}
