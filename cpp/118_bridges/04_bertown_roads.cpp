// n 个路口，m 条路，连在一起。要把每条路都改成单行道，改完以后，随便两个路口，还是要能互相走到。
// 做得到，就打印每条路的方向；做不到，打印 0
// 对应原库：class191/Code04_BertownRoads1.java、class191/Code04_BertownRoads2.java
// 测试链接：https://www.luogu.com.cn/problem/CF118E
//
// 输入：第一行 n（最大 10 万）、m（最大 30 万）；后面 m 行，每行一条路的两头。没有两条一样的路，也没有自己连自己的
// 输出：m 行，每行 u v，是从 u 开到 v。谁先谁后都行，有很多种改法，打印一种就行
// 样例输入：
// 6 8
// 1 2
// 2 3
// 1 3
// 4 5
// 4 6
// 5 6
// 2 4
// 3 5
// 样例输出：
// 1 2
// 2 3
// 3 1
// 5 4
// 4 6
// 6 5
// 4 2
// 3 5

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, M = 300005;

int n, m;
vector<pair<int, int>> g[N];
int cur[N], dfn[N], low[N], tim, from[N];
pair<int, int> ans[M];  // i 号路，从 first 开到 second

bool tarjan(int s) {  // 有割边，就做不到，返回 false
    vector<int> path = {s};
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) dfn[u] = low[u] = ++tim;
        if (cur[u] < (int)g[u].size()) {
            auto [v, i] = g[u][cur[u]++];
            if (i == from[u]) continue;
            // v 没走过，dfn[v] 是 0，这是往下走的路；v 比 u 早，这是往回走的路。走的时候朝哪边，就定成哪边。
            // v 比 u 晚，就是从 v 那一头已经定好了
            if (dfn[v] < dfn[u]) ans[i] = {u, v};
            if (!dfn[v]) {
                from[v] = i;
                path.push_back(v);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
            continue;
        }
        if (dfn[u] == low[u] && u != s) return false;
        path.pop_back();
        if (!path.empty()) low[path.back()] = min(low[path.back()], low[u]);
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    if (!tarjan(1)) {
        cout << 0 << "\n";
        return 0;
    }
    for (int i = 1; i <= m; i++) cout << ans[i].first << " " << ans[i].second << "\n";
    return 0;
}
