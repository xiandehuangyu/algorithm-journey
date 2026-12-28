// 一棵树有 n 个点，每条边上有一个数，一开始都是 0。m 次操作：一条路上的边，都加 1；问某一条边现在是几
// 对应原库：class162/Code01_GrassPlanting1.java、class162/Code01_GrassPlanting2.java
// 测试链接：https://www.luogu.com.cn/problem/P3038
//
// 输入：第一行 n、m（最大都是 10 万）；后面 n - 1 行，每行两个点，之间有一条边；再 m 行，每行一个操作：
//       P u v：从 u 走到 v，路上的边都加 1；Q u v：u 和 v 之间就有一条边，问这条边是几
// 输出：每次问，打印一行
// 样例输入：
// 4 6
// 1 4
// 2 4
// 3 4
// P 2 3
// P 1 3
// Q 3 4
// P 1 4
// Q 2 4
// Q 1 4
// 样例输出：
// 2
// 1
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, m;
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N];
// 除了根，每个点往上都正好有一条边。边上的数，就写在下面的那个点上
int c[N];  // 树状数组，放的是差分：一段都加 1，只要改两个地方；问一个数，就是问前缀和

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

void add(int x, int v) {
    for (; x <= n; x += x & -x) c[x] += v;
}

int query(int x) {
    int ans = 0;
    for (; x; x -= x & -x) ans += c[x];
    return ans;
}

// 从 u 走到 v，路上的边切成几段。只有最后一段和以前不一样：最上面的那个点不要
vector<pair<int, int>> cut(int u, int v) {
    vector<pair<int, int>> r;
    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);
        r.push_back({dfn[top[u]], dfn[u]});  // 链头也要：它往上的边，马上就要走过去
        u = fa[top[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    r.push_back({dfn[u] + 1, dfn[v]});  // u 是最近公共祖先，它往上的边不在路上，所以加 1
    return r;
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
    prepare(1);
    while (m--) {
        char op;
        int u, v;
        cin >> op >> u >> v;
        if (op == 'P') {
            for (auto [l, r] : cut(u, v)) add(l, 1), add(r + 1, -1);
        } else {
            cout << query(max(dfn[u], dfn[v])) << "\n";  // 下面的那个点，排得靠后
        }
    }
    return 0;
}
