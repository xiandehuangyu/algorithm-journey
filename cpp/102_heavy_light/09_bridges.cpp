// 有 n 个景点，编号 0 到 n - 1，n - 1 座桥把它们连成一棵树，每座桥有一个愉悦度。m 次操作：改一座桥；
// 一条路上的桥都变成相反数；问一条路上的和、最大的、最小的
// 对应原库：class162/Code02_NationalTour1.java、class162/Code02_NationalTour2.java
// 测试链接：https://www.luogu.com.cn/problem/P1505
//
// 输入：第一行 n（最大 20 万）；后面 n - 1 行，每行 u、v、w：u 和 v 之间有一座桥，愉悦度是 w；
//       再一行 m（最大 20 万）；再 m 行，每行一个操作：
//       C i w：第 i 座桥改成 w；N u v：从 u 走到 v，路上都变成相反数；
//       SUM u v：路上的和；MAX u v：路上最大的；MIN u v：路上最小的。愉悦度一直在 -1000 到 1000 之间
// 输出：每次问，打印一行
// 样例输入：
// 3
// 0 1 1
// 1 2 2
// 8
// SUM 0 2
// MAX 0 2
// N 0 1
// SUM 0 2
// MIN 0 2
// C 1 3
// SUM 0 2
// MAX 0 2
// 样例输出：
// 3
// 2
// 1
// -1
// 5
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, INF = 1e9;
int n, m;
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N];
int eu[N], ev[N];  // 第 i 座桥，两头是谁

struct Node {
    int sum, mx, mn;
} t[N << 2];
bool rev[N << 2];  // 欠孩子的账：要不要变成相反数。变两次等于没变

const Node EMPTY = {0, -INF, INF};

Node join(Node l, Node r) {
    return {l.sum + r.sum, max(l.mx, r.mx), min(l.mn, r.mn)};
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
        int next = dfn[u] + 1;
        if (son[u]) top[son[u]] = top[u], dfn[son[u]] = next, next += sz[son[u]];
        for (int v : g[u])
            if (v != fa[u] && v != son[u]) top[v] = v, dfn[v] = next, next += sz[v];
    }
}

void lazy(int i) {
    t[i] = {-t[i].sum, -t[i].mn, -t[i].mx};  // 最大的，是以前最小的变过来的
    rev[i] ^= 1;
}

void down(int i) {
    if (!rev[i]) return;
    lazy(i << 1), lazy(i << 1 | 1);
    rev[i] = false;
}

void change(int i, int l, int r, int x, int v) {
    if (l == r) {
        t[i] = {v, v, v};
        return;
    }
    int mid = (l + r) >> 1;
    down(i);  // 只改一个数，也要先把账还清，不然改完又被旧账变成相反数
    if (x <= mid) change(i << 1, l, mid, x, v);
    else change(i << 1 | 1, mid + 1, r, x, v);
    t[i] = join(t[i << 1], t[i << 1 | 1]);
}

void flip(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return lazy(i);
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) flip(i << 1, l, mid, x, y);
    if (y > mid) flip(i << 1 | 1, mid + 1, r, x, y);
    t[i] = join(t[i << 1], t[i << 1 | 1]);
}

Node query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[i];
    int mid = (l + r) >> 1;
    down(i);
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
    if (u != v) r.push_back({dfn[u] + 1, dfn[v]});  // u 和 v 是同一个点，这一段一条边都没有
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    vector<int> w(n);
    for (int i = 1; i < n; i++) {
        cin >> eu[i] >> ev[i] >> w[i];
        eu[i]++, ev[i]++;  // 编号都加 1，0 留着表示"没有"
        g[eu[i]].push_back(ev[i]);
        g[ev[i]].push_back(eu[i]);
    }
    prepare(1);
    auto low = [](int i) { return max(dfn[eu[i]], dfn[ev[i]]); };  // 第 i 座桥，写在哪一格
    for (int i = 1; i < n; i++) change(1, 1, n, low(i), w[i]);
    cin >> m;
    while (m--) {
        string op;
        int u, v;
        cin >> op >> u >> v;
        if (op == "C") {
            change(1, 1, n, low(u), v);
            continue;
        }
        u++, v++;
        Node ans = EMPTY;
        for (auto [l, r] : cut(u, v)) {
            if (op == "N") flip(1, 1, n, l, r);
            else ans = join(ans, query(1, 1, n, l, r));
        }
        if (op == "SUM") cout << ans.sum << "\n";
        if (op == "MAX") cout << ans.mx << "\n";
        if (op == "MIN") cout << ans.mn << "\n";
    }
    return 0;
}
