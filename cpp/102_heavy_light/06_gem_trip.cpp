// 一棵树有 n 座城市，每座城市的宝石有一个价格。q 次旅行：从 a 走到 b，路上可以买一个宝石，再走到后面的城市卖掉，
// 问最多赚多少。走完以后，路上每座城市的价格都涨 v
// 对应原库：class161/Code06_Tourism1.java、class161/Code06_Tourism2.java
// 测试链接：https://www.luogu.com.cn/problem/P3976
//
// 输入：第一行 n（最大 5 万）；第二行 n 个数，是每座城市的价格；后面 n - 1 行，每行两座城市，之间有一条路；
//       再一行 q（最大 5 万）；再 q 行，每行 a、b、v。价格一直不超过 10^9
// 输出：每次旅行，打印一行，最多赚多少。赚不到就是 0
// 样例输入：
// 3
// 1 2 3
// 1 2
// 2 3
// 2
// 1 2 100
// 1 3 100
// 样例输出：
// 1
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 50005, INF = 1e9;
int n, q, a[N];
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N], at[N];

struct Node {
    int mx, mn;    // 最贵的、最便宜的
    int go, back;  // 从左走到右，最多赚多少；从右走到左，最多赚多少
} t[N << 2];
int tag[N << 2];

const Node EMPTY = {-INF, INF, 0, 0};

// l 在左边，r 在右边。最好的一次买卖：两座城市都在 l，或者都在 r，或者一边一座
Node join(const Node& l, const Node& r) {
    return {max(l.mx, r.mx), min(l.mn, r.mn),
            max({l.go, r.go, r.mx - l.mn}),       // 从左往右走：先到 l，在 l 买，在 r 卖
            max({l.back, r.back, l.mx - r.mn})};  // 从右往左走：先到 r，在 r 买，在 l 卖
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

void lazy(int i, int v) {
    t[i].mx += v, t[i].mn += v;  // 大家都涨 v，差多少不会变，所以 go 和 back 不用动
    tag[i] += v;
}

void down(int i) {
    if (tag[i] == 0) return;
    lazy(i << 1, tag[i]);
    lazy(i << 1 | 1, tag[i]);
    tag[i] = 0;
}

void build(int i, int l, int r) {
    if (l == r) {
        t[i] = {a[at[l]], a[at[l]], 0, 0};
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    t[i] = join(t[i << 1], t[i << 1 | 1]);
}

void add(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) return lazy(i, v);
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) add(i << 1, l, mid, x, y, v);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, v);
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
    r.push_back({dfn[u], dfn[v]});
    return r;
}

// 从 u 走到 v，最多赚多少
int ask(int u, int v) {
    Node fromU = EMPTY, fromV = EMPTY;  // 从 u 往上走过的、从 v 往上走过的。左边都是靠上的一头
    while (top[u] != top[v]) {
        if (dep[top[u]] >= dep[top[v]]) {
            fromU = join(query(1, 1, n, dfn[top[u]], dfn[u]), fromU);
            u = fa[top[u]];
        } else {
            fromV = join(query(1, 1, n, dfn[top[v]], dfn[v]), fromV);
            v = fa[top[v]];
        }
    }
    if (dep[u] >= dep[v]) fromU = join(query(1, 1, n, dfn[v], dfn[u]), fromU);
    else fromV = join(query(1, 1, n, dfn[u], dfn[v]), fromV);
    // 先走前一半，是从下往上，也就是从右往左；再走后一半，是从上往下，从左往右
    return max({fromU.back, fromV.go, fromV.mx - fromU.mn});
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    prepare(1);
    build(1, 1, n);
    cin >> q;
    while (q--) {
        int u, v, w;
        cin >> u >> v >> w;
        cout << ask(u, v) << "\n";
        for (auto [l, r] : cut(u, v)) add(1, 1, n, l, r, w);
    }
    return 0;
}
