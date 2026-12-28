// 一棵树有 n 个点，每个点有一种颜色。m 次操作：把一条路上的点都染成颜色 c；问一条路上有几段颜色。
// 连着的、颜色一样的点，算一段：112221 是 3 段
// 对应原库：class161/Code05_Coloring1.java、class161/Code05_Coloring2.java
// 测试链接：https://www.luogu.com.cn/problem/P2486
//
// 输入：第一行 n、m（最大都是 10 万）；第二行 n 个数，是每个点的颜色（1 到 10^9）；
//       后面 n - 1 行，每行两个点，之间有一条边；再 m 行，每行一个操作：
//       C u v c：从 u 走到 v，路上的点都染成 c；Q u v：从 u 走到 v，路上有几段颜色
// 输出：每次问，打印一行
// 样例输入：
// 6 5
// 2 2 1 2 1 1
// 1 2
// 1 3
// 2 4
// 2 5
// 2 6
// Q 3 5
// C 2 1 1
// Q 3 5
// C 5 1 2
// Q 3 5
// 样例输出：
// 3
// 1
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, m, a[N];
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N], at[N];

struct Node {
    int l, r, c;  // 最左边的颜色、最右边的颜色、有几段
} t[N << 2];
int to[N << 2];  // 欠孩子的账：全部染成什么颜色。颜色都比 0 大，所以 0 就是没有欠

Node join(Node x, Node y) {
    if (x.c == 0) return y;  // 有一边是空的
    if (y.c == 0) return x;
    return {x.l, y.r, x.c + y.c - (x.r == y.l)};  // 碰上的两个颜色一样，是同一段，多数了一次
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

void lazy(int i, int c) {
    t[i] = {c, c, 1};
    to[i] = c;
}

void down(int i) {
    if (to[i] == 0) return;
    lazy(i << 1, to[i]);
    lazy(i << 1 | 1, to[i]);
    to[i] = 0;
}

void build(int i, int l, int r) {
    if (l == r) {
        t[i] = {a[at[l]], a[at[l]], 1};
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    t[i] = join(t[i << 1], t[i << 1 | 1]);
}

void paint(int i, int l, int r, int x, int y, int c) {
    if (x <= l && r <= y) return lazy(i, c);
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) paint(i << 1, l, mid, x, y, c);
    if (y > mid) paint(i << 1 | 1, mid + 1, r, x, y, c);
    t[i] = join(t[i << 1], t[i << 1 | 1]);
}

Node query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[i];
    int mid = (l + r) >> 1;
    down(i);
    Node ans = {0, 0, 0};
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

// 从 u 走到 v，路上有几段颜色
int ask(int u, int v) {
    Node fromU = {0, 0, 0}, fromV = {0, 0, 0};  // 从 u 往上走过的、从 v 往上走过的。左边都是靠上的一头
    while (top[u] != top[v]) {
        if (dep[top[u]] >= dep[top[v]]) {
            fromU = join(query(1, 1, n, dfn[top[u]], dfn[u]), fromU);  // 新走的在上面，放在左边
            u = fa[top[u]];
        } else {
            fromV = join(query(1, 1, n, dfn[top[v]], dfn[v]), fromV);
            v = fa[top[v]];
        }
    }
    if (dep[u] >= dep[v]) fromU = join(query(1, 1, n, dfn[v], dfn[u]), fromU);
    else fromV = join(query(1, 1, n, dfn[u], dfn[v]), fromV);
    return fromU.c + fromV.c - (fromU.l == fromV.l);  // 两半在最上面碰头：碰上的是两个左边
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    prepare(1);
    build(1, 1, n);
    while (m--) {
        char op;
        int u, v, c;
        cin >> op >> u >> v;
        if (op == 'C') {
            cin >> c;
            for (auto [l, r] : cut(u, v)) paint(1, 1, n, l, r, c);
        } else {
            cout << ask(u, v) << "\n";
        }
    }
    return 0;
}
