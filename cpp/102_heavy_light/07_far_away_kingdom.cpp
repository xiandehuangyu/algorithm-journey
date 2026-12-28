// 一棵树有 n 座城市，每座城市有一个防御值。首都就是这棵树的根。m 次操作：把首都换到另一座城市；
// 把一条路上的防御值都改成 v；问现在 x 的子树里，防御值最小是多少
// 对应原库：class161/Code07_FarAway1.java、class161/Code07_FarAway2.java
// 测试链接：https://www.luogu.com.cn/problem/P3979
//
// 输入：第一行 n、m（最大都是 10 万）；后面 n - 1 行，每行两座城市，之间有一条路；再一行 n 个数，是每座城市的防御值，
//       都比 0 大，比 2^31 小；再一行，一开始的首都；再 m 行，每行一个操作：
//       1 x：首都换成 x；2 x y v：从 x 走到 y，路上都改成 v；3 x：问现在 x 的子树里最小的
// 输出：每次问，打印一行
// 样例输入：
// 3 7
// 1 2
// 1 3
// 1 2 3
// 1
// 3 1
// 2 1 1 6
// 3 1
// 2 2 2 5
// 3 1
// 2 3 3 4
// 3 1
// 样例输出：
// 1
// 2
// 3
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, m, a[N];
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N], at[N];
int mn[N << 2], to[N << 2];  // to 是欠孩子的账：全部改成几。防御值都比 0 大，所以 0 就是没有欠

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
    mn[i] = to[i] = v;
}

void down(int i) {
    if (to[i] == 0) return;
    lazy(i << 1, to[i]);
    lazy(i << 1 | 1, to[i]);
    to[i] = 0;
}

void build(int i, int l, int r) {
    if (l == r) {
        mn[i] = a[at[l]];
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    mn[i] = min(mn[i << 1], mn[i << 1 | 1]);
}

void change(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) return lazy(i, v);
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) change(i << 1, l, mid, x, y, v);
    if (y > mid) change(i << 1 | 1, mid + 1, r, x, y, v);
    mn[i] = min(mn[i << 1], mn[i << 1 | 1]);
}

int query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return mn[i];
    int mid = (l + r) >> 1;
    down(i);
    int ans = INT_MAX;
    if (x <= mid) ans = min(ans, query(i << 1, l, mid, x, y));
    if (y > mid) ans = min(ans, query(i << 1 | 1, mid + 1, r, x, y));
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

// c 在 x 的下面。从 x 往下走到 c，第一步走的是哪个孩子
int step(int c, int x) {
    while (top[c] != top[x]) {
        if (fa[top[c]] == x) return top[c];  // 这条链是从 x 开出来的，链头就是那个孩子
        c = fa[top[c]];
    }
    return son[x];  // 走到和 x 同一条链上了，那就是重儿子
}

// 首都是 c 的时候，x 的子树里最小的
int ask(int c, int x) {
    if (c == x) return mn[1];                // x 就是根，子树是整棵树
    int l = dfn[x], r = dfn[x] + sz[x] - 1;  // 拿 1 当根的时候，x 的子树
    // 首都不在里面：子树没有变
    if (dfn[c] < l || dfn[c] > r) return query(1, 1, n, l, r);
    // 首都在里面，是从孩子 v 那边下去的。那一边现在成了 x 的上面，剩下的全在 x 的下面
    int v = step(c, x);
    int ans = query(1, 1, n, 1, dfn[v] - 1);
    if (dfn[v] + sz[v] <= n) ans = min(ans, query(1, 1, n, dfn[v] + sz[v], n));
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) cin >> a[i];
    prepare(1);  // 一直拿 1 当根，只排一次。首都换了也不重新排
    build(1, 1, n);
    int c;
    cin >> c;
    while (m--) {
        int op, x, y, v;
        cin >> op >> x;
        if (op == 1) {
            c = x;
        } else if (op == 2) {
            cin >> y >> v;
            for (auto [l, r] : cut(x, y)) change(1, 1, n, l, r, v);  // 路和谁当根没有关系
        } else {
            cout << ask(c, x) << "\n";
        }
    }
    return 0;
}
