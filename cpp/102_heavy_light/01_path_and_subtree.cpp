// 一棵树有 n 个点，每个点有一个数。m 次操作：一条路上的点，都加上 z；问一条路上的和；
// 一整棵子树的点，都加上 z；问一整棵子树的和
// 对应原库：class161/Code01_HLD1.java、class161/Code01_HLD2.java
// 测试链接：https://www.luogu.com.cn/problem/P3384
//
// 输入：第一行 n、m（最大都是 10 万）、根是谁、MOD（最大 2^30）；第二行 n 个数；
//       后面 n - 1 行，每行两个点，之间有一条边；再 m 行，每行一个操作：
//       1 x y z：从 x 走到 y，路上的点都加上 z；2 x y：从 x 走到 y，路上的和；
//       3 x z：x 的子树，每个点都加上 z；4 x：x 的子树的和
// 输出：每次问，打印一行，是和除以 MOD 的余数
// 样例输入：
// 5 5 2 24
// 7 3 7 8 0
// 1 2
// 1 5
// 3 1
// 4 1
// 3 4 2
// 3 2 2
// 4 5
// 1 5 1 3
// 2 1 3
// 样例输出：
// 2
// 21

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;
int n, m, root;
ll MOD, a[N];
vector<int> g[N];
int fa[N], dep[N], sz[N];  // 父亲、第几层、子树有几个点
int son[N];                // 重儿子：子树最大的那个孩子。没有孩子就是 0
int top[N];                // 这条链最上面的点
int dfn[N], at[N];         // dfn[u]：u 排第几个；at[i]：排第 i 个的是谁
ll sum[N << 2], tag[N << 2];

void prepare() {
    vector<int> order = {root};  // 一层一层地走。不用递归：树可能是一条很长的链
    dep[root] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : g[u])
            if (v != fa[u]) fa[v] = u, dep[v] = dep[u] + 1, order.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) {  // 倒着走，孩子一定比父亲先算好
        int u = order[i], f = fa[u];
        sz[u]++;  // 孩子的都加进来了，再加上自己
        sz[f] += sz[u];
        if (sz[u] > sz[son[f]]) son[f] = u;
    }
    top[root] = root, dfn[root] = 1;
    for (int u : order) {
        at[dfn[u]] = u;
        int next = dfn[u] + 1;
        if (son[u]) {  // 重儿子紧跟着 u 排，和 u 是同一条链
            top[son[u]] = top[u], dfn[son[u]] = next;
            next += sz[son[u]];  // 它的整棵子树排完，才轮到下一个孩子
        }
        for (int v : g[u])
            if (v != fa[u] && v != son[u]) {  // 别的孩子，各自另开一条链
                top[v] = v, dfn[v] = next;
                next += sz[v];
            }
    }
}

void up(int i) {
    sum[i] = (sum[i << 1] + sum[i << 1 | 1]) % MOD;
}

void lazy(int i, int len, ll v) {
    sum[i] = (sum[i] + v * len) % MOD;
    tag[i] = (tag[i] + v) % MOD;
}

void down(int i, int l, int r) {
    if (tag[i] == 0) return;
    int mid = (l + r) >> 1;
    lazy(i << 1, mid - l + 1, tag[i]);
    lazy(i << 1 | 1, r - mid, tag[i]);
    tag[i] = 0;
}

void build(int i, int l, int r) {
    if (l == r) {
        sum[i] = a[at[l]] % MOD;  // 线段树的第 l 个，放的是排第 l 的那个点。不是 a[l]
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);
}

void add(int i, int l, int r, int x, int y, ll v) {
    if (x <= l && r <= y) return lazy(i, r - l + 1, v);
    int mid = (l + r) >> 1;
    down(i, l, r);
    if (x <= mid) add(i << 1, l, mid, x, y, v);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, v);
    up(i);
}

ll query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return sum[i];
    int mid = (l + r) >> 1;
    down(i, l, r);
    ll ans = 0;
    if (x <= mid) ans += query(i << 1, l, mid, x, y);
    if (y > mid) ans += query(i << 1 | 1, mid + 1, r, x, y);
    return ans % MOD;
}

// 从 u 走到 v 的路，切成几段。每一段都是连着排的，记成 {从第几个, 到第几个}
vector<pair<int, int>> cut(int u, int v) {
    vector<pair<int, int>> r;
    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);  // 看链头，不是看 u 和 v：链头深的先走
        r.push_back({dfn[top[u]], dfn[u]});
        u = fa[top[u]];  // 这条链走完了，走到上面的一条链
    }
    if (dep[u] > dep[v]) swap(u, v);
    r.push_back({dfn[u], dfn[v]});  // 在同一条链上了，中间就是最后一段
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> root >> MOD;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    prepare();
    build(1, 1, n);
    while (m--) {
        int op, x, y;
        ll z;
        cin >> op >> x;
        if (op == 1) {
            cin >> y >> z;
            for (auto [l, r] : cut(x, y)) add(1, 1, n, l, r, z % MOD);
        } else if (op == 2) {
            cin >> y;
            ll ans = 0;
            for (auto [l, r] : cut(x, y)) ans += query(1, 1, n, l, r);
            cout << ans % MOD << "\n";
        } else if (op == 3) {
            cin >> z;
            add(1, 1, n, dfn[x], dfn[x] + sz[x] - 1, z % MOD);  // 子树是连续的一段
        } else {
            cout << query(1, 1, n, dfn[x], dfn[x] + sz[x] - 1) << "\n";
        }
    }
    return 0;
}
