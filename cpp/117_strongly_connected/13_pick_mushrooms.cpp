// n 个树丛，m 条单向的小路，路上有蘑菇。走一次就全采走，然后长出新的：原来的个数乘恢复系数，去掉小数。
// 从 s 出发，随便走，最多采多少？
// 对应原库：class190/Code02_PickMushroom1.java、class190/Code02_PickMushroom2.java
// 测试链接：https://www.luogu.com.cn/problem/P2656
//
// 输入：第一行 n（最大 8 万）、m（最大 20 万）；后面 m 行，每行：起点、终点、一开始几个蘑菇、
//       恢复系数（0～0.8，最多一位小数）；最后一行 s
// 输出：最多采多少，保证不超过 2147483647
// 样例输入：
// 3 3
// 1 2 4 0.5
// 1 3 7 0.1
// 2 3 4 0.6
// 1
// 样例输出：
// 8

#include <bits/stdc++.h>
using namespace std;

const int N = 80005;

struct Edge {
    int v, w, r;  // 走到 v，有 w 个蘑菇。r 是恢复系数乘 10，变成整数，就没有误差
};

int n, m, s;
vector<Edge> g[N];
vector<pair<int, int>> h[N];  // 缩成点以后的图：{走到哪一块, 路上几个蘑菇}
int cur[N], dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
long long inner[N];  // 第 x 块里面的路，来回走到采光，一共多少
long long best[N];   // best[x]：从第 x 块出发，最多采多少

void tarjan(int st) {
    vector<int> path = {st};  // 不用递归：可能是一条很长的链
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
        if (cur[u] < (int)g[u].size()) {
            int v = g[u][cur[u]++].v;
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

// 一条路，一直走到采光，一共采多少
long long pickAll(long long w, int r) {
    long long all = 0;
    while (w) {
        all += w;
        w = w * r / 10;  // 每次最多剩八成，很快就没有了
    }
    return all;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v, w;
        double r;
        cin >> u >> v >> w >> r;
        g[u].push_back({v, w, (int)(r * 10 + 0.5)});  // 加 0.5 再去掉小数，就是四舍五入
    }
    cin >> s;
    tarjan(s);
    for (int u = 1; u <= n; u++) {
        if (!belong[u]) continue;
        int x = belong[u];
        for (Edge e : g[u]) {
            int y = belong[e.v];
            if (x == y) inner[x] += pickAll(e.w, e.r);  // 在块里，走过去还能绕回来，想走几次都行
            else h[x].push_back({y, e.w});              // 出了这一块就回不来，只能走一次
        }
    }
    for (int x = 1; x <= cnt; x++) {
        for (auto [y, w] : h[x]) best[x] = max(best[x], w + best[y]);
        best[x] += inner[x];
    }
    cout << best[belong[s]] << "\n";
    return 0;
}
