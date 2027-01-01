// n 个点，m 条边，连在一起。有 k 个点提供 A 服务，有 l 个点提供 B 服务，一个点可以两种都提供。
// 每个点都要能走到一个提供 A 的，也要能走到一个提供 B 的。断开一条边以后，有的点做不到了，这条边就是关键的。
// 找出所有关键的边
// 对应原库：class191/Code03_CriticalNetworkLines1.java、class191/Code03_CriticalNetworkLines2.java
// 测试链接：https://www.luogu.com.cn/problem/P7687
//
// 输入：第一行 n（最大 10 万）、m（最大 100 万）、k、l；第二行 k 个点，提供 A；第三行 l 个点，提供 B；
//       后面 m 行，每行一条边
// 输出：第一行，有几条；后面每行，是一条关键的边的两头。谁先谁后都行
// 样例输入：
// 9 10 3 4
// 2 4 5
// 4 9 8 3
// 1 2
// 4 1
// 2 3
// 4 2
// 1 5
// 5 6
// 6 7
// 6 8
// 7 9
// 8 7
// 样例输出：
// 3
// 2 3
// 7 9
// 5 6

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, k, l;
vector<pair<int, int>> g[N];
int cur[N], dfn[N], low[N], tim, from[N];
int a[N], b[N];  // u 和它下面的点里，有几个提供 A，有几个提供 B
vector<pair<int, int>> ans;

void tarjan(int s) {
    vector<int> path = {s};
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) dfn[u] = low[u] = ++tim;
        if (cur[u] < (int)g[u].size()) {
            auto [v, i] = g[u][cur[u]++];
            if (i == from[u]) continue;
            if (!dfn[v]) {
                from[v] = i;
                path.push_back(v);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
            continue;
        }
        path.pop_back();
        if (path.empty()) break;  // u 是出发的点，上面没有边了
        int p = path.back();
        low[p] = min(low[p], low[u]);
        a[p] += a[u], b[p] += b[u];
        // 断开 p 和 u 中间的割边，分成两半：下面的一半是 u 和它下面的点，上面的一半是剩下的。
        // 有一半，A 或者 B 一个也没有，就是关键的。下面有了全部的 k 个，就是上面一个也没有
        bool lack = a[u] == 0 || a[u] == k || b[u] == 0 || b[u] == l;
        if (dfn[u] == low[u] && lack) ans.push_back({p, u});
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k >> l;
    for (int i = 0; i < k; i++) {
        int u;
        cin >> u;
        a[u] = 1;
    }
    for (int i = 0; i < l; i++) {
        int u;
        cin >> u;
        b[u] = 1;
    }
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    tarjan(1);
    cout << ans.size() << "\n";
    for (auto [u, v] : ans) cout << u << " " << v << "\n";
    return 0;
}
