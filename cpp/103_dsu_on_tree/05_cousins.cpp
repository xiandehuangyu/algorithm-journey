// 一片森林，有 n 个人。v 往上走 k 步是 a，a 往下正好 k 层的，除了 v 自己，都叫 v 的 k 级表亲
// 问 m 次：v 有几个 k 级表亲？往上走不了 k 步，就是 0 个
// 对应原库：class163/Code05_BloodCousins1.java、class163/Code05_BloodCousins2.java
// 测试链接：https://www.luogu.com.cn/problem/CF208E
// 测试链接：https://codeforces.com/problemset/problem/208/E
//
// 输入：第一行 n（最大 10 万）；第二行 n 个数，第 i 个是 i 的父亲（没有父亲写 0）；
//       第三行 m（最大 10 万）；后面 m 行，每行 v、k（都在 1 到 n 之间）
// 输出：一行 m 个数
// 样例输入：
// 6
// 0 1 1 0 4 4
// 7
// 1 1
// 1 2
// 2 1
// 2 2
// 4 1
// 5 1
// 6 1
// 样例输出：
// 0 0 1 0 0 1 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, m, ans[N];
vector<int> g[N];
vector<pair<int, int>> ask[N];  // ask[a]：问 a 的子树，{第几层, 第几个问题}
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N], at[N];
int cnt[N];  // 桶：每一层有几个人

void prepare() {
    vector<int> order = {0};
    for (int i = 0; i <= n; i++) {
        int u = order[i];
        for (int v : g[u]) dep[v] = dep[u] + 1, order.push_back(v);
    }
    for (int i = n; i >= 1; i--) {
        int u = order[i], f = fa[u];
        sz[u]++;
        if (f == 0) continue;
        sz[f] += sz[u];
        if (sz[u] > sz[son[f]]) son[f] = u;
    }
    for (int u : order) {
        at[dfn[u]] = u;
        int next = dfn[u] + 1;
        if (son[u]) top[son[u]] = top[u], dfn[son[u]] = next, next += sz[son[u]];
        for (int v : g[u])
            if (v != son[u]) top[v] = v, dfn[v] = next, next += sz[v];
    }
}

int up(int u, int k) {  // 从 u 往上走 k 步，到哪里。沿着重链跳，和第 102 章一样
    while (dfn[u] - dfn[top[u]] < k) {
        k -= dfn[u] - dfn[top[u]] + 1;
        u = fa[top[u]];
    }
    return at[dfn[u] - k];
}

void solve(int t) {
    int u = t;
    while (son[u]) u = son[u];
    for (; u != fa[t]; u = fa[u]) {
        cnt[dep[u]]++;
        for (int i = dfn[u] + 1 + sz[son[u]]; i < dfn[u] + sz[u]; i++) cnt[dep[at[i]]]++;
        for (auto [d, i] : ask[u]) ans[i] = cnt[d] - 1;  // 去掉 v 自己
    }
    for (int i = dfn[t]; i < dfn[t] + sz[t]; i++) cnt[dep[at[i]]] = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> fa[i];
        g[fa[i]].push_back(i);
    }
    prepare();
    cin >> m;
    for (int i = 1; i <= m; i++) {
        int v, k;
        cin >> v >> k;
        // 根是第 1 层，所以往上最多走 dep[v] - 1 步。走得了，就把问题记到 a 那里：a 的子树里，第 dep[v] 层有几个
        if (k < dep[v]) ask[up(v, k)].push_back({dep[v], i});
    }
    for (int u = 1; u <= n; u++)
        if (u != son[fa[u]]) solve(u);
    for (int i = 1; i <= m; i++) cout << ans[i] << " ";
    cout << "\n";
    return 0;
}
