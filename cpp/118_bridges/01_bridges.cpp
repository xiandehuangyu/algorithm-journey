// n 个点，m 条边，边没有方向。断开一条边，它的两头就互相走不到了，这样的边叫割边。找出所有的割边
// 对应原库：class191/Code01_CutEdge1.java、class191/Code01_CutEdge2.java
// 测试链接：https://www.luogu.com.cn/problem/U582665
//
// 输入：第一行 n（最大 50 万）、m（最大 200 万）；后面 m 行，每行 u v，是一条边。先读到的是 1 号边，再是 2 号……
//       这些点不一定都连在一起
// 输出：第一行，有几条割边；第二行，它们的编号，从小到大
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
// 2
// 1 8

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, M = 2000005;

int n, m;
vector<pair<int, int>> g[N];  // g[u] 里放 {v, i}：走 i 号边，能到 v
int cur[N];                   // u 的边，已经看过几条了
int dfn[N], low[N], tim;
int from[N];     // 第一次走到 u，走的是几号边。出发的点没有，是 0
bool bridge[M];  // i 号边是不是割边

void tarjan(int s) {
    vector<int> path = {s};  // 手里的路，从 s 走到 path.back()。点很多，不用递归
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) dfn[u] = low[u] = ++tim;  // 第一次来
        if (cur[u] < (int)g[u].size()) {       // 还有边没看
            auto [v, i] = g[u][cur[u]++];
            if (i == from[u]) continue;  // 就是从这条边过来的，不能再从它回去
            if (!dfn[v]) {               // 没走过，往下走
                from[v] = i;
                path.push_back(v);
            } else {  // 走过，u 多了一条回去的路
                low[u] = min(low[u], dfn[v]);
            }
            continue;
        }
        // u 和它下面的点，都回不到比 u 更早的点。断开过来的那条边，就回不去了
        if (dfn[u] == low[u]) bridge[from[u]] = true;  // 出发的点，写在 0 号上，后面不看它
        path.pop_back();                               // 退一步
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
        g[u].push_back({v, i});  // 一条边，两头都要放，编号一样
        g[v].push_back({u, i});
    }
    for (int u = 1; u <= n; u++)
        if (!dfn[u]) tarjan(u);
    cout << count(bridge + 1, bridge + m + 1, true) << "\n";
    for (int i = 1; i <= m; i++)
        if (bridge[i]) cout << i << " ";
    cout << "\n";
    return 0;
}
