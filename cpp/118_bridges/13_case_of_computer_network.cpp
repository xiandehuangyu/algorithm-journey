// n 个点，m 条边，不一定都连在一起。要给每条边定一个方向。有 q 条消息，第 i 条要从 s 传到 d。能不能让每条消息都传得到？
// 对应原库：class192/Code06_OneDirection1.java、class192/Code06_OneDirection2.java
// 测试链接：https://www.luogu.com.cn/problem/CF555E
//
// 输入：第一行 n、m、q（都是最大 20 万）；后面 m 行，每行一条边，两个点之间可能不止一条；再后面 q 行，每行 s d
// 输出：能就打印 Yes，不能就打印 No
// 样例输入：
// 4 4 2
// 1 2
// 1 3
// 2 3
// 3 4
// 1 3
// 4 2
// 样例输出：
// Yes

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, H = 18;  // 最多往上走 199999 步，比 2 的 18 次方小

int n, m, q;
vector<pair<int, int>> g[N];
int cur[N], dfn[N], low[N], tim, from[N], sta[N], top, belong[N], cnt;
int to[N][H], dep[N], root[N];  // 每一片缩成一棵树以后：往上跳 2 的 p 次方步到哪一块；在第几层；最上面的是哪一块
int up[N], down[N];             // 第 x 块上面的割边，有几条消息要往上走，有几条要往下走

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

int lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int p = H - 1; p >= 0; p--)
        if (dep[to[x][p]] >= dep[y]) x = to[x][p];
    if (x == y) return x;
    for (int p = H - 1; p >= 0; p--)
        if (to[x][p] != to[y][p]) x = to[x][p], y = to[y][p];
    return to[x][0];
}

bool solve() {
    while (q--) {
        int s, d;
        cin >> s >> d;
        int x = belong[s], y = belong[d];
        if (root[x] != root[y]) return false;  // 本来就不连着
        int z = lca(x, y);
        up[x]++, up[z]--;      // 从 x 往上走到 z
        down[y]++, down[z]--;  // 从 z 往下走到 y
    }
    for (int x = 1; x <= cnt; x++) {         // 下面的编号都小，轮到 x，下面的都加上来了
        if (up[x] && down[x]) return false;  // 一条割边，两边都要走
        up[to[x][0]] += up[x];
        down[to[x][0]] += down[x];
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> q;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    for (int u = 1; u <= n; u++)
        if (!dfn[u]) tarjan(u);
    for (int u = 1; u <= n; u++)
        for (auto [v, i] : g[u])
            if (belong[u] < belong[v]) to[belong[u]][0] = belong[v];
    for (int x = cnt; x >= 1; x--) {  // 上面的编号都大，倒着算
        int y = to[x][0];
        dep[x] = dep[y] + 1;
        root[x] = y ? root[y] : x;
        for (int p = 1; p < H; p++) to[x][p] = to[to[x][p - 1]][p - 1];
    }
    cout << (solve() ? "Yes" : "No") << "\n";
    return 0;
}
