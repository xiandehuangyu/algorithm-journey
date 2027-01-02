// n 个城市，flights[i] = {u, v, w} 表示从 u 到 v 的航班，价格 w。从 src 到 dst，中间最多转机 k 次，最少花多少钱？去不了返回 -1（Bellman-Ford）
// 对应原库：class065/Code03_BellmanFord.java
// 测试链接：https://leetcode.cn/problems/cheapest-flights-within-k-stops/
//
// 输入：第一行 n m src dst k；接下来 m 行，每行 u v w（2 <= n <= 100，0 <= m <= n*(n-1)/2，1 <= w <= 10^4，0 <= k < n，城市编号从 0 开始）
// 输出：最少花多少钱
// 样例输入：
// 4 5 0 3 1
// 0 1 100
// 1 2 100
// 2 0 100
// 1 3 600
// 2 3 200
// 样例输出：
// 700

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
    const int INF = 1e9;  // 不能用 INT_MAX，因为下面要拿它做加法，会溢出
    vector<int> cur(n, INF);  // cur[v]：坐不超过 i 次航班，到 v 最少花多少钱。i 是现在做了几轮
    cur[src] = 0;
    for (int i = 0; i <= k; i++) {  // 转机 k 次，就是坐 k + 1 次航班，所以做 k + 1 轮
        // 每一轮，只能在上一轮的基础上，多坐一次航班。所以要用上一轮的数，不能用这一轮刚改过的，否则一轮里可能连着坐好几次
        vector<int> pre = cur;
        for (auto& f : flights)
            cur[f[1]] = min(cur[f[1]], pre[f[0]] + f[2]);  // 还到不了的是 INF，加上价格只会更大，min 不会选它
    }
    return cur[dst] == INF ? -1 : cur[dst];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s, t, k;
    cin >> n >> m >> s >> t >> k;
    vector<vector<int>> f(m, vector<int>(3));
    for (auto& e : f) cin >> e[0] >> e[1] >> e[2];
    cout << findCheapestPrice(n, f, s, t, k) << "\n";
    return 0;
}
