// 一棵树有 n 个点，每个点有一个数。q 次操作：改掉一个点的数；问从 u 走到 v 的路上，最大的数是几；问路上的和
// 对应原库：class161/Code03_PathMaxAndSum1.java、class161/Code03_PathMaxAndSum2.java
// 测试链接：https://www.luogu.com.cn/problem/P2590
//
// 输入：第一行 n（最大 3 万）；后面 n - 1 行，每行两个点，之间有一条边；再一行 n 个数，都在 -30000 到 30000 之间；
//       再一行 q（最大 20 万）；再 q 行，每行一个操作：
//       CHANGE u t：点 u 的数改成 t；QMAX u v：路上最大的数；QSUM u v：路上的和
// 输出：每次问，打印一行
// 样例输入：
// 4
// 1 2
// 2 3
// 4 1
// 4 2 1 3
// 12
// QMAX 3 4
// QMAX 3 3
// QMAX 3 2
// QMAX 2 3
// QSUM 3 4
// QSUM 2 1
// CHANGE 1 5
// QMAX 3 4
// CHANGE 3 6
// QMAX 3 4
// QMAX 2 4
// QSUM 3 4
// 样例输出：
// 4
// 1
// 2
// 2
// 10
// 6
// 5
// 6
// 5
// 16

#include <bits/stdc++.h>
using namespace std;

const int N = 30005, INF = 1e9;
int n, q, a[N];
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N], at[N];

// 一段里要问的几样东西，放在一起。两段拼起来怎么算，只写一遍
struct Node {
    int mx, sum;
} t[N << 2];

const Node EMPTY = {-INF, 0};  // 一个数都没有。最大的不能写 0：路上可能全是负数

Node join(Node l, Node r) {
    return {max(l.mx, r.mx), l.sum + r.sum};
}

void prepare(int root) {
    vector<int> order = {root};
    dep[root] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : g[u])
            if (v != fa[u]) fa[v] = u, dep[v] = dep[u] + 1, order.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], f = fa[u];
        sz[u]++;
        sz[f] += sz[u];
        if (sz[u] > sz[son[f]]) son[f] = u;
    }
    top[root] = root, dfn[root] = 1;
    for (int u : order) {
        at[dfn[u]] = u;
        int next = dfn[u] + 1;
        if (son[u]) top[son[u]] = top[u], dfn[son[u]] = next, next += sz[son[u]];
        for (int v : g[u])
            if (v != fa[u] && v != son[u]) top[v] = v, dfn[v] = next, next += sz[v];
    }
}

void build(int i, int l, int r) {
    if (l == r) {
        t[i] = {a[at[l]], a[at[l]]};
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    t[i] = join(t[i << 1], t[i << 1 | 1]);
}

// 第 x 个改成 v。一次只改一个，用不着欠账
void change(int i, int l, int r, int x, int v) {
    if (l == r) {
        t[i] = {v, v};
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) change(i << 1, l, mid, x, v);
    else change(i << 1 | 1, mid + 1, r, x, v);
    t[i] = join(t[i << 1], t[i << 1 | 1]);
}

Node query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[i];
    int mid = (l + r) >> 1;
    Node ans = EMPTY;
    if (x <= mid) ans = join(ans, query(i << 1, l, mid, x, y));
    if (y > mid) ans = join(ans, query(i << 1 | 1, mid + 1, r, x, y));
    return ans;
}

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) cin >> a[i];
    prepare(1);  // 题目没有说根是谁，谁当根都一样
    build(1, 1, n);
    cin >> q;
    while (q--) {
        string op;
        int u, v;
        cin >> op >> u >> v;
        if (op == "CHANGE") {
            change(1, 1, n, dfn[u], v);
            continue;
        }
        Node ans = EMPTY;
        for (auto [l, r] : cut(u, v)) ans = join(ans, query(1, 1, n, l, r));
        cout << (op == "QMAX" ? ans.mx : ans.sum) << "\n";
    }
    return 0;
}
