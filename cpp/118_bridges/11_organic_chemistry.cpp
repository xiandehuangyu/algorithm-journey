// n 个碳，m 根键，连在一起。把在同一个环上的碳，都并成一个。每次问两个碳之间的路上，一共有几个碳，两头也算，
// 用二进制打印。两个碳之间可能有好几根键，这不算环
// 对应原库：class192/Code04_GodCheat1.java、class192/Code04_GodCheat2.java
// 测试链接：https://www.luogu.com.cn/problem/P2783
//
// 输入：第一行 n（最大 1 万）、m（最大 5 万）；后面 m 行，每行一根键；再一行 q，是问几次；后面 q 行，每行 u v
// 输出：q 行，每行一个二进制数
// 样例输入：
// 3 2
// 1 2
// 2 3
// 2
// 1 2
// 2 3
// 样例输出：
// 10
// 10

#include <bits/stdc++.h>
using namespace std;

const int N = 10005, H = 14;  // 最多往上走 9999 步，比 2 的 14 次方小

int n, m, q;
vector<int> g[N];
int dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
int to[N][H], dep[N];  // 缩成一棵树以后：从第 x 块往上跳 2 的 p 次方步，到哪一块；第 x 块在第几层

void tarjan(int u, int p) {  // p：从哪个点过来的
    dfn[u] = low[u] = ++tim;
    sta[++top] = u;
    for (int v : g[u]) {
        if (v == p) continue;  // 别的题，跳过的是边。这道题说，两个点之间有好几根键，也不算环，所以回 p 的全都跳过
        if (!dfn[v]) {
            tarjan(v, u);
            low[u] = min(low[u], low[v]);
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        cnt++;
        int v;
        do {
            v = sta[top--];
            belong[v] = cnt;
        } while (v != u);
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    tarjan(1, 0);
    for (int u = 1; u <= n; u++)
        for (int v : g[u])
            if (belong[u] < belong[v]) to[belong[u]][0] = belong[v];
    for (int x = cnt; x >= 1; x--) {  // 上面的编号都大，倒着算，轮到 x，上面的都算好了
        dep[x] = dep[to[x][0]] + 1;
        for (int p = 1; p < H; p++) to[x][p] = to[to[x][p - 1]][p - 1];
    }
    cin >> q;
    while (q--) {
        int u, v;
        cin >> u >> v;
        int x = belong[u], y = belong[v];
        int d = dep[x] + dep[y] - 2 * dep[lca(x, y)] + 1;  // 前面是走几步，再加 1，就是几个点
        string s;
        for (; d; d /= 2) s += '0' + d % 2;
        reverse(s.begin(), s.end());
        cout << s << "\n";
    }
    return 0;
}
