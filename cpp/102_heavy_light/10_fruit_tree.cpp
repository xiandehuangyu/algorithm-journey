// 一棵树有 n 个点，每条树枝上有几个果子。有四种操作：第 k 条树枝改成 w 个；一条路上的树枝都改成 w 个；
// 一条路上的树枝都多 w 个；问一条路上，果子最多的树枝有几个
// 对应原库：class162/Code03_UnderMoon1.java、class162/Code03_UnderMoon2.java
// 测试链接：https://www.luogu.com.cn/problem/P4315
//
// 输入：第一行 n（最大 10 万）；后面 n - 1 行，每行 u、v、w：u 和 v 之间有一条树枝，上面有 w 个果子；
//       再后面每行一个操作（最多 10 万个），看到 Stop 就结束：
//       Change k w：第 k 条改成 w；Cover u v w：路上都改成 w；Add u v w：路上都多 w；Max u v：路上最多的
//       果子一直不超过 10^9 个
// 输出：每次问，打印一行
// 样例输入：
// 4
// 1 2 8
// 1 3 7
// 3 4 9
// Max 2 4
// Cover 2 4 5
// Add 1 4 10
// Change 1 16
// Max 2 4
// Stop
// 样例输出：
// 9
// 16

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n;
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N];
int eu[N], ev[N];

struct Node {
    int mx, tag, to;  // 最多的；欠孩子的：先都改成 to，再都加上 tag
    bool has;         // 有没有欠"改成"。不能看 to 是不是 0：真的可以改成 0 个
} t[N << 2];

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
        int next = dfn[u] + 1;
        if (son[u]) top[son[u]] = top[u], dfn[son[u]] = next, next += sz[son[u]];
        for (int v : g[u])
            if (v != fa[u] && v != son[u]) top[v] = v, dfn[v] = next, next += sz[v];
    }
}

void lazySet(int i, int v) {
    t[i] = {v, 0, v, true};  // 以前欠的"加上"，全部作废
}

void lazyAdd(int i, int v) {
    t[i].mx += v;
    t[i].tag += v;
}

void down(int i) {
    if (t[i].has) {
        lazySet(i << 1, t[i].to), lazySet(i << 1 | 1, t[i].to);
        t[i].has = false;
    }
    if (t[i].tag) {
        lazyAdd(i << 1, t[i].tag), lazyAdd(i << 1 | 1, t[i].tag);
        t[i].tag = 0;
    }
}

// cover 是 true，就是都改成 v；是 false，就是都加上 v
void update(int i, int l, int r, int x, int y, bool cover, int v) {
    if (x <= l && r <= y) return cover ? lazySet(i, v) : lazyAdd(i, v);
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) update(i << 1, l, mid, x, y, cover, v);
    if (y > mid) update(i << 1 | 1, mid + 1, r, x, y, cover, v);
    t[i].mx = max(t[i << 1].mx, t[i << 1 | 1].mx);
}

int query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[i].mx;
    int mid = (l + r) >> 1;
    down(i);
    int ans = 0;
    if (x <= mid) ans = max(ans, query(i << 1, l, mid, x, y));
    if (y > mid) ans = max(ans, query(i << 1 | 1, mid + 1, r, x, y));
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
    if (u != v) r.push_back({dfn[u] + 1, dfn[v]});
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    vector<int> w(n);
    for (int i = 1; i < n; i++) {
        cin >> eu[i] >> ev[i] >> w[i];
        g[eu[i]].push_back(ev[i]);
        g[ev[i]].push_back(eu[i]);
    }
    prepare(1);
    auto low = [](int i) { return max(dfn[eu[i]], dfn[ev[i]]); };
    for (int i = 1; i < n; i++) update(1, 1, n, low(i), low(i), true, w[i]);
    string op;
    while (cin >> op && op != "Stop") {
        int u, v, x;
        cin >> u >> v;
        if (op == "Change") {
            update(1, 1, n, low(u), low(u), true, v);
        } else if (op == "Max") {
            int ans = 0;
            for (auto [l, r] : cut(u, v)) ans = max(ans, query(1, 1, n, l, r));
            cout << ans << "\n";
        } else {
            cin >> x;
            for (auto [l, r] : cut(u, v)) update(1, 1, n, l, r, op == "Cover", x);
        }
    }
    return 0;
}
