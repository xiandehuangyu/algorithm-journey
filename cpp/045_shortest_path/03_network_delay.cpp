// n 个网络节点，times[i] = {u, v, w} 表示信号从 u 传到 v 要 w 的时间。从 k 发出信号，多久之后所有节点都收到？有节点收不到就返回 -1
// 对应原库：class064/Code01_DijkstraLeetcode.java
// 测试链接：https://leetcode.cn/problems/network-delay-time/
//
// 输入：第一行 n m k；接下来 m 行，每行 u v w（1 <= n <= 100，1 <= m <= 6000，0 <= w <= 100，节点编号从 1 开始）
// 输出：多久之后所有节点都收到
// 样例输入：
// 4 3 2
// 2 1 1
// 2 3 1
// 3 4 1
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int networkDelayTime(vector<vector<int>>& times, int n, int k) {
    vector<vector<pair<int, int>>> g(n + 1);
    for (auto& t : times) g[t[0]].push_back({t[1], t[2]});
    vector<int> dist(n + 1, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[k] = 0;
    pq.push({0, k});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : g[u])
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
    }
    // 信号是同时往各个方向传的，最后一个收到的节点，就是离 k 最远的那个
    int ans = *max_element(dist.begin() + 1, dist.end());  // 从 1 开始，0 号不存在，dist[0] 一直是 INT_MAX
    return ans == INT_MAX ? -1 : ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<int>> t(m, vector<int>(3));
    for (auto& e : t) cin >> e[0] >> e[1] >> e[2];
    cout << networkDelayTime(t, n, k) << "\n";
    return 0;
}
