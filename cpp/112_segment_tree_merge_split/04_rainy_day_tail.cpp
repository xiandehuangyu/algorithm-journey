// 一棵树有 n 座房子。发 m 次粮：从 x 到 y 路上的每座房子（两头也算），都发一袋第 z 种粮。
// 全都发完以后，每座房子里，最多的是哪一种？一样多的，要编号最小的；一袋都没有，就打印 0
// 对应原库：class181/Code03_RainyDayTail1.java、class181/Code03_RainyDayTail2.java
// 测试链接：https://www.luogu.com.cn/problem/P4556
//
// 输入：第一行 n 和 m（最大都是 10 万）；后面 n - 1 行，每行两座房子，之间有一条路；
//       再 m 行，每行 x、y、z（z 最大 10 万）
// 输出：n 行
// 样例输入：
// 5 3
// 1 2
// 3 1
// 3 4
// 5 3
// 2 3 3
// 1 5 2
// 3 3 3
// 样例输出：
// 2
// 3
// 3
// 0
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, Z = 100000, T = N * 4 * 18;  // 发一次粮，做 4 个记号；一个记号一条线，最多 18 格

int n, m, ans[N];
vector<int> g[N], order;
int fa[N], dep[N], sz[N], son[N], top[N];
int root[N];                     // root[u]：u 的子树里所有的记号，放在哪棵线段树里
int ls[T], rs[T], most[T], tot;  // most[i]：这一格管着一段种类，里面最多的那一种，有几袋

// 父亲、深度、重链，和第 102 章一样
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

// 第 i 棵树里，第 x 种多了 v 袋（v 是 1 或者 -1）。树还是空的，就现在新建
void add(int &i, int l, int r, int x, int v) {
    if (!i) i = ++tot;
    if (l == r) {
        most[i] += v;
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) add(ls[i], l, mid, x, v);
    else add(rs[i], mid + 1, r, x, v);
    most[i] = max(most[ls[i]], most[rs[i]]);
}

int merge(int p, int q, int l, int r) {
    if (!p || !q) return p + q;
    if (l == r) {  // 到叶子了，是同一种粮：袋数加起来
        most[p] += most[q];
        return p;
    }
    int mid = (l + r) / 2;
    ls[p] = merge(ls[p], ls[q], l, mid);
    rs[p] = merge(rs[p], rs[q], mid + 1, r);
    most[p] = max(most[ls[p]], most[rs[p]]);  // 最多的不能直接加：两边最多的，可能不是同一种
    return p;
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
    prepare();
    while (m--) {
        int x, y, z;
        cin >> x >> y >> z;
        int c = lca(x, y);
        add(root[x], 1, Z, z, 1);  // 树上差分，和第 76 章一样：两头加 1，碰头的地方和它的父亲减 1
        add(root[y], 1, Z, z, 1);
        add(root[c], 1, Z, z, -1);
        add(root[fa[c]], 1, Z, z, -1);
    }
    for (int k = n - 1; k >= 0; k--) {
        int u = order[k], i = root[u], l = 1, r = Z;  // 孩子都合进来了，这棵树就是 u 这座房子里的粮
        if (most[i] > 0) {
            while (l < r) {  // 往下找最多的那一种。左边也有这么多，就走左边，编号小
                int mid = (l + r) / 2;
                if (most[ls[i]] == most[i]) i = ls[i], r = mid;
                else i = rs[i], l = mid + 1;
            }
            ans[u] = l;
        }
        root[fa[u]] = merge(root[fa[u]], root[u], 1, Z);
    }
    for (int i = 1; i <= n; i++) cout << ans[i] << "\n";
    return 0;
}
