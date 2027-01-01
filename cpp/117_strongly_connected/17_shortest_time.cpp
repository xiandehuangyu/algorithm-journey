// n 台电脑，m 条单向的线路，每条传一次要花一些时间。互相都能传到的电脑，在同一个局域网里，之间传东西不花时间
// 从 1 号传到 n 号，最少花多少时间？
// 对应原库：class190/Code06_MinimumTime1.java、class190/Code06_MinimumTime2.java
// 测试链接：https://www.luogu.com.cn/problem/P2169
//
// 输入：第一行 n（最大 20 万）、m（最大 100 万）；后面 m 行，每行 u v w：从 u 传到 v，要花 w
// 输出：最少花多少时间，保证 int 放得下。题面没有说传不到怎么办，传不到就打印 -1
// 样例输入：
// 5 5
// 1 2 1
// 2 3 6
// 3 4 1
// 4 2 1
// 3 5 2
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
const long long INF = 1e18;

int n, m;
vector<pair<int, int>> g[N];  // {走到哪里, 花多少}
int cur[N], dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
long long dist[N];

void tarjan(int s) {
    vector<int> path = {s};  // 不用递归：可能是一条很长的链
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
        if (cur[u] < (int)g[u].size()) {
            int v = g[u][cur[u]++].first;
            if (!dfn[v]) path.push_back(v);
            else if (!belong[v]) low[u] = min(low[u], dfn[v]);
            continue;
        }
        if (dfn[u] == low[u]) {
            cnt++;
            int v;
            do {
                v = sta[top--];
                belong[v] = cnt;
            } while (v != u);
        }
        path.pop_back();
        if (!path.empty()) low[path.back()] = min(low[path.back()], low[u]);
    }
}

// Dijkstra，只改了一个地方：同一块里的边，不花时间
long long dijkstra() {
    fill(dist, dist + N, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> q;
    dist[1] = 0;
    q.push({0, 1});
    while (!q.empty()) {
        auto [d, u] = q.top();
        q.pop();
        if (d > dist[u]) continue;  // 旧的，后来又找到了更近的
        for (auto [v, w] : g[u]) {
            long long t = d + (belong[u] == belong[v] ? 0 : w);
            if (t < dist[v]) {
                dist[v] = t;
                q.push({t, v});
            }
        }
    }
    return dist[n] == INF ? -1 : dist[n];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
    }
    tarjan(1);  // 从 1 号传不到的，用不上
    cout << dijkstra() << "\n";
    return 0;
}
