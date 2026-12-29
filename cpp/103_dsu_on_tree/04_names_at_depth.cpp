// 一片森林，有 n 个人，每个人有一个名字，名字可能一样。问 m 次：v 往下正好 k 层的那些人，一共有几种名字？
// 对应原库：class163/Code04_DifferntName1.java、class163/Code04_DifferntName2.java
// 测试链接：https://www.luogu.com.cn/problem/CF246E
// 测试链接：https://codeforces.com/problemset/problem/246/E
//
// 输入：第一行 n（最大 10 万）；后面 n 行，每行一个名字（最多 20 个小写字母）、父亲是谁（没有父亲写 0）；
//       再一行 m（最大 10 万）；后面 m 行，每行 v、k（都在 1 到 n 之间）
// 输出：每次问，打印一行
// 样例输入：
// 6
// pasha 0
// gerald 1
// gerald 1
// valera 2
// igor 3
// olesya 1
// 5
// 1 1
// 1 2
// 1 3
// 3 1
// 6 1
// 样例输出：
// 2
// 2
// 0
// 1
// 0

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, m, c[N], ans[N];
string name[N];
vector<int> g[N];
vector<pair<int, int>> ask[N];  // ask[v]：问 v 的问题，{往下几层, 第几个问题}
int fa[N], dep[N], sz[N], son[N], dfn[N], at[N];
int cnt[N];
int kinds[N * 2];  // kinds[d]：第 d 层有几种名字。会问到第 dep[v] + k 层，最大是 2n，所以要开两倍

void prepare() {
    vector<int> order = {0};  // 没有父亲的，父亲写的是 0。从 0 开始走，几棵树就当成一棵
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
    for (int u : order) {  // 0 排第 0 个，别的点排第 1 到 n 个
        at[dfn[u]] = u;
        int next = dfn[u] + 1;
        if (son[u]) dfn[son[u]] = next, next += sz[son[u]];
        for (int v : g[u])
            if (v != son[u]) dfn[v] = next, next += sz[v];
    }
}

void add(int u) {
    if (++cnt[c[u]] == 1) kinds[dep[u]]++;
}

void solve(int t) {
    int u = t;
    while (son[u]) u = son[u];
    for (; u != fa[t]; u = fa[u]) {
        add(u);
        for (int i = dfn[u] + 1 + sz[son[u]]; i < dfn[u] + sz[u]; i++) add(at[i]);
        for (auto [k, i] : ask[u]) ans[i] = kinds[dep[u] + k];
    }
    for (int i = dfn[t]; i < dfn[t] + sz[t]; i++) cnt[c[at[i]]] = kinds[dep[at[i]]] = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> name[i] >> fa[i];
        g[fa[i]].push_back(i);
    }
    prepare();
    // 层数和名字都一样的，才算同一种颜色。这样就不用给每一层单独开一个桶
    map<pair<int, string>, int> id;
    for (int i = 1; i <= n; i++) {
        int& x = id[{dep[i], name[i]}];
        if (x == 0) x = id.size();
        c[i] = x;
    }
    cin >> m;
    for (int i = 1; i <= m; i++) {
        int v, k;
        cin >> v >> k;
        ask[v].push_back({k, i});
    }
    for (int u = 1; u <= n; u++)
        if (u != son[fa[u]]) solve(u);
    for (int i = 1; i <= m; i++) cout << ans[i] << "\n";
    return 0;
}
