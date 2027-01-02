// 单源最短路模板（Dijkstra）：有向图，边的长度都不是负数，求从 s 出发到每个点最少要走多远
// 对应原库：class064/Code01_DijkstraLeetcode.java
// 测试链接：https://www.luogu.com.cn/problem/P4779 （整个文件直接提交）
//
// 输入：第一行 n m s；接下来 m 行，每行 u v w，表示从 u 到 v 有一条长 w 的边（1 <= n <= 10^5，1 <= m <= 2*10^5，0 <= w <= 10^9，所有 w 加起来不超过 10^9）
// 输出：s 到 1、2、……、n 的距离（保证都能走到）
// 样例输入：
// 4 6 1
// 1 2 2
// 2 3 2
// 2 4 1
// 1 3 5
// 3 4 3
// 1 4 4
// 样例输出：
// 0 2 4 3

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
vector<pair<int, int>> g[N];  // g[u] 里放 {v, w}
int dist[N];                  // 从 s 到每个点，现在知道的最短距离。题目保证所有 w 加起来不超过 1e9，int 放得下

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s;
    cin >> n >> m >> s;
    while (m--) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
    }
    fill(dist + 1, dist + n + 1, INT_MAX);
    // {距离, 点}，小根堆。距离必须放在前面，因为 pair 先比较前面的
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        // 堆不能修改里面的记录，发现更短的路时，只能再放一份新的，旧的还留在里面。
        // 取出来的比 dist 大，就是旧的，不要。少了这一句，答案还是对的，但是会很慢
        if (d > dist[u]) continue;
        // 到这里，d 就是 u 最终的答案：堆里别的点都不比它近，边又没有负的，绕过去再走到 u 不会更近
        for (auto [v, w] : g[u])
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
    }
    for (int i = 1; i <= n; i++) cout << dist[i] << " \n"[i == n];
    return 0;
}
