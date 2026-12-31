// 一棵树有 n 个点。m 个人第 0 秒同时出发，第 i 个人从 s 跑到 t，走最近的路，一秒走一条边，到了就结束。
// 每个点有一个观察员，第 j 个点的只在第 w[j] 秒看一眼。每个观察员，能看到几个人？
// 对应原库：class181/Code04_LoveRunning1.java、class181/Code04_LoveRunning2.java
// 测试链接：https://www.luogu.com.cn/problem/P1600
//
// 输入：第一行 n 和 m（最大都是 30 万）；后面 n - 1 行，每行两个点，之间有一条边；
//       然后一行 n 个数，是每个点的 w（0 到 n）；再 m 行，每行 s 和 t
// 输出：一行 n 个数
// 样例输入：
// 6 3
// 2 3
// 1 2
// 1 4
// 4 5
// 4 6
// 0 2 5 1 2 3
// 1 5
// 1 3
// 2 6
// 样例输出：
// 2 0 0 1 1 1

#include <bits/stdc++.h>
using namespace std;

const int N = 300005, T = N * 4 * 21;  // 一个人做 4 个记号；一个记号一条线，下标到 60 万，最多 21 格

int n, m, w[N], ans[N];
vector<int> g[N], order;
int fa[N], dep[N], sz[N], son[N], top[N];
int up[N], down[N];             // 往上跑的、往下跑的，分开放：up[u]、down[u] 是 u 的两棵线段树
int ls[T], rs[T], cnt[T], tot;  // 只问某一个下标是几，所以只有叶子上的数有用

void prepare() {
    order = {1};
    dep[1] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : g[u])
            if (v != fa[u]) fa[v] = u, dep[v] = dep[u] + 1, order.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], f = fa[u];
        sz[u]++, sz[f] += sz[u];
        if (sz[u] > sz[son[f]]) son[f] = u;
    }
    for (int u : order) top[u] = u == son[fa[u]] ? top[fa[u]] : u;
}

int lca(int a, int b) {
    while (top[a] != top[b]) {
        if (dep[top[a]] < dep[top[b]]) swap(a, b);
        a = fa[top[a]];
    }
    return dep[a] < dep[b] ? a : b;
}

void add(int &i, int l, int r, int x, int v) {
    if (!i) i = ++tot;
    if (l == r) {
        cnt[i] += v;
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) add(ls[i], l, mid, x, v);
    else add(rs[i], mid + 1, r, x, v);
}

int merge(int p, int q) {
    if (!p || !q) return p + q;
    cnt[p] += cnt[q];  // 不是叶子的，两边都是 0，加了也没有影响
    ls[p] = merge(ls[p], ls[q]);
    rs[p] = merge(rs[p], rs[q]);
    return p;
}

// 第 i 棵树里，下标 x 上是几
int ask(int i, int l, int r, int x) {
    while (i && l < r) {
        int mid = (l + r) / 2;
        if (x <= mid) i = ls[i], r = mid;
        else i = rs[i], l = mid + 1;
    }
    return cnt[i];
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
    for (int i = 1; i <= n; i++) cin >> w[i];
    prepare();
    int R = 2 * n;  // 下标从 1 到 2n
    while (m--) {
        int s, t;
        cin >> s >> t;
        int c = lca(s, t);
        add(up[s], 1, R, dep[s], 1);  // 往上跑的一段，是 s 到 c。这一段里，深度加时间总是 dep[s]
        add(up[fa[c]], 1, R, dep[s], -1);
        int x = 2 * dep[c] - dep[s] + n;  // 往下跑的一段，深度减时间总是这个数。可能是负的，所以加上 n
        add(down[t], 1, R, x, 1);
        add(down[c], 1, R, x, -1);  // c 已经算在往上跑的那一段里，这里不能再算
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], f = fa[u];
        ans[u] = ask(up[u], 1, R, dep[u] + w[u]) + ask(down[u], 1, R, dep[u] - w[u] + n);
        up[f] = merge(up[f], up[u]);
        down[f] = merge(down[f], down[u]);
    }
    for (int i = 1; i <= n; i++) cout << ans[i] << " ";
    cout << "\n";
    return 0;
}
