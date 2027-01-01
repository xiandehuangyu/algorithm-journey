// n 个点，m 条边。同一块里的点，随便断开一条边，还是能互相走到，这样的一块叫边双连通分量。求出所有的边双连通分量
// 对应原库：class191/Code05_EBCC1.java、class191/Code05_EBCC2.java
// 测试链接：https://www.luogu.com.cn/problem/P8436
//
// 输入：第一行 n（最大 50 万）、m（最大 200 万）；后面 m 行，每行 u v，是一条边。
//       这些点不一定都连在一起，边可能重复，也可能自己连自己
// 输出：第一行，有几块；后面每行一块，先是有几个点，再是这些点。谁先谁后都行
// 样例输入：
// 7 8
// 1 3
// 2 4
// 3 5
// 2 5
// 6 4
// 2 5
// 6 3
// 2 7
// 样例输出：
// 3
// 1 7
// 5 6 4 2 5 3
// 1 1

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

int n, m;
vector<pair<int, int>> g[N];
int cur[N], dfn[N], low[N], tim, from[N];
int sta[N], top;  // 走到了，还没有分好块的点
vector<vector<int>> ans;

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
        if (dfn[u] == low[u]) {  // 过来的那条边是割边，断开它，栈里从 u 往上，就是一块
            ans.push_back({});
            int v;
            do {
                v = sta[top--];
                ans.back().push_back(v);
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
    for (int u = 1; u <= n; u++)
        if (!dfn[u]) tarjan(u);
    cout << ans.size() << "\n";
    for (auto& block : ans) {
        cout << block.size();
        for (int u : block) cout << " " << u;
        cout << "\n";
    }
    return 0;
}
