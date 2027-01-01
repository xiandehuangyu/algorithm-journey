// 一棵树有 n 个点，把 1～n 填到点上，每个数用一次。m 条要求：
// 1 a b c：从 a 到 b 的路上，c 上的数最小；2 a b c：从 a 到 b 的路上，c 上的数最大。填得出来吗？
// 写法 1：树链剖分，把路切成几段，再交给线段树连边
// 对应原库：class195/Code06_BeautifulTreeHLD1.java、class195/Code06_BeautifulTreeHLD2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1904F
//
// 输入：第一行 n、m（最大都是 20 万）；后面 n - 1 行，每行两个点，之间有一条边；再 m 行，每行一条要求，c 一定在路上
// 输出：n 个数，是 1 号、2 号……n 号点上填的。填不出来，打印 -1。有很多种填法，打印哪一种都可以
// 样例输入：
// 7 5
// 1 2
// 1 3
// 1 4
// 3 5
// 4 6
// 3 7
// 1 6 5 1
// 2 6 7 3
// 1 2 7 1
// 1 7 5 7
// 2 4 2 2
// 样例输出：
// 1 5 7 2 6 3 4

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, T = N * 3;

int n, m;
vector<int> tr[N];
int fa[N], dep[N], sz[N], son[N], top[N];
int dfn[N], at[N];  // dfn[u]：u 排第几个；at[i]：排第 i 个的是谁
int ls[T], rs[T], tot;
vector<int> g[T];  // g[u] 里有 v：u 要比 v 小。1～n 是排第几个的点，后面的是格子
int deg[T], ans[N];

void prepare() {
    vector<int> order = {1};
    dep[1] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : tr[u])
            if (v != fa[u]) fa[v] = u, dep[v] = dep[u] + 1, order.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], f = fa[u];
        sz[u]++;
        sz[f] += sz[u];
        if (sz[u] > sz[son[f]]) son[f] = u;
    }
    top[1] = dfn[1] = 1;
    for (int u : order) {
        at[dfn[u]] = u;
        int next = dfn[u] + 1;
        if (son[u]) {  // 重儿子紧跟着排，一条链上的点就是连着的一段
            top[son[u]] = top[u], dfn[son[u]] = next;
            next += sz[son[u]];
        }
        for (int v : tr[u])
            if (v != fa[u] && v != son[u]) {
                top[v] = v, dfn[v] = next;
                next += sz[v];
            }
    }
}

// 从 u 走到 v 的路，切成几段。每一段都是连着排的，记成 {从第几个, 到第几个}
vector<pair<int, int>> cut(int u, int v) {
    vector<pair<int, int>> r;
    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);
        r.push_back({dfn[top[u]], dfn[u]});
        u = fa[top[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    r.push_back({dfn[u], dfn[v]});
    return r;
}

void add(int u, int v) {
    g[u].push_back(v);
    deg[v]++;
}

// 出树：格子上的数，比这一段里的每个数都大
int buildOut(int l, int r) {
    if (l == r) return l;
    int i = ++tot, mid = (l + r) / 2;
    ls[i] = buildOut(l, mid);
    rs[i] = buildOut(mid + 1, r);
    add(ls[i], i);
    add(rs[i], i);
    return i;
}

// 入树：格子上的数，比这一段里的每个数都小
int buildIn(int l, int r) {
    if (l == r) return l;
    int i = ++tot, mid = (l + r) / 2;
    ls[i] = buildIn(l, mid);
    rs[i] = buildIn(mid + 1, r);
    add(i, ls[i]);
    add(i, rs[i]);
    return i;
}

void rangeTo(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) return add(i, v);
    int mid = (l + r) / 2;
    if (x <= mid) rangeTo(ls[i], l, mid, x, y, v);
    if (y > mid) rangeTo(rs[i], mid + 1, r, x, y, v);
}

void toRange(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) return add(v, i);
    int mid = (l + r) / 2;
    if (x <= mid) toRange(ls[i], l, mid, x, y, v);
    if (y > mid) toRange(rs[i], mid + 1, r, x, y, v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        tr[u].push_back(v);
        tr[v].push_back(u);
    }
    prepare();
    tot = n;
    int outRoot = buildOut(1, n), inRoot = buildIn(1, n);
    // 排第 x～y 的点，都和排第 c 的点比大小
    auto link = [&](int op, int x, int y, int c) {
        if (x > y) return;
        if (op == 1) toRange(inRoot, 1, n, x, y, c);  // c 最小，c 比它们都小
        else rangeTo(outRoot, 1, n, x, y, c);         // c 最大，它们都比 c 小
    };
    while (m--) {
        int op, a, b, c;
        cin >> op >> a >> b >> c;
        c = dfn[c];
        for (auto [x, y] : cut(a, b)) {
            if (x <= c && c <= y) {  // c 也在这一段里。不能自己比自己小，所以分成左右两半
                link(op, x, c - 1, c);
                link(op, c + 1, y, c);
            } else {
                link(op, x, y, c);
            }
        }
    }
    // 拓扑排序：比它小的都填好了，才轮到它。从 1 开始，一个一个往大的填
    vector<int> q;
    for (int i = 1; i <= tot; i++)
        if (deg[i] == 0) q.push_back(i);
    int now = 0;
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        if (u <= n) ans[at[u]] = ++now;  // 格子只是帮忙传话的，不占数
        for (int v : g[u])
            if (--deg[v] == 0) q.push_back(v);
    }
    if ((int)q.size() < tot) {  // 有的一直没轮到，就是绕成了一圈，谁也不能最小
        cout << "-1\n";
        return 0;
    }
    for (int i = 1; i <= n; i++) cout << ans[i] << " ";
    cout << "\n";
    return 0;
}
