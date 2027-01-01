// n 个点，m 条边，连在一起。选两个点 s、t，让从 s 到 t 不管怎么走都要经过的边，越多越好。最多有几条？
// 对应原库：class192/Code02_MostBridges1.java、class192/Code02_MostBridges2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1000E
//
// 输入：第一行 n、m（都是最大 30 万）；后面 m 行，每行一条边
// 输出：最多有几条
// 样例输入：
// 5 5
// 1 2
// 2 3
// 3 1
// 4 1
// 5 2
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 300005;

int n, m;
vector<pair<int, int>> g[N];
int cur[N], dfn[N], low[N], tim, from[N], sta[N], top, belong[N], cnt;
int fa[N];    // 缩成一棵树以后，第 x 块上面是哪一块
int down[N];  // 从第 x 块开始，只往下走，最多走几条割边

void tarjan(int s) {
    vector<int> path = {s};
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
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
    tarjan(1);
    for (int u = 1; u <= n; u++)
        for (auto [v, i] : g[u])
            if (belong[u] < belong[v]) fa[belong[u]] = belong[v];

    int ans = 0;
    for (int x = 1; x < cnt; x++) {  // 下面的编号都小，轮到 x，down[x] 已经算好了。最上面的是 cnt，不用再往上
        int y = fa[x];
        ans = max(ans, down[y] + down[x] + 1);  // 在 y 拐弯：一边是前面来过的里最长的，一边是 x 这边的
        down[y] = max(down[y], down[x] + 1);
    }
    cout << ans << "\n";
    return 0;
}
