// 一棵树有 n 个点，1 是根。m 次问 a、k：有几组 (b, c)，满足 a、b、c 是三个不同的点，
// a 和 b 都是 c 的祖先，而且 a 和 b 之间最多隔 k 条边？
// 对应原库：class158/Code05_MoreImpressive1.java、class158/Code05_MoreImpressive2.java
// 测试链接：https://www.luogu.com.cn/problem/P3899
//
// 输入：第一行 n、m（最大都是 3 × 10^5）；后面 n - 1 行，每行两个点，之间有一条边；再 m 行，每行 a、k（1 到 n）
// 输出：每次问，打印一行
// 样例输入：
// 5 3
// 1 2
// 1 3
// 2 4
// 4 5
// 2 2
// 4 1
// 2 3
// 样例输出：
// 3
// 1
// 3

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 300005, T = N * 20;  // 每个点最多新建 20 个

vector<int> g[N];
int fa[N], dep[N], sz[N];  // 父亲、离根几条边、子树里有几个点（自己也算）
int dfn[N], id[N];         // u 是第几个走到的；第几个走到的是谁
int root[N];               // root[i]：前 i 个走到的点，都放进去的树
int ls[T], rs[T], tot;
ll sum[T];  // 这一格管着一段深度，里面每个点的 sz - 1，加起来

// 深度 x 的地方，加上 v
int add(int i, int l, int r, int x, int v) {
    int j = ++tot;
    ls[j] = ls[i], rs[j] = rs[i], sum[j] = sum[i] + v;
    if (l == r) return j;
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = add(ls[i], l, mid, x, v);
    else rs[j] = add(rs[i], mid + 1, r, x, v);
    return j;
}

// 第 v 棵减第 u 棵，深度在 x 到 y 之间的，加起来
ll query(int u, int v, int l, int r, int x, int y) {
    if (x <= l && r <= y) return sum[v] - sum[u];
    int mid = (l + r) / 2;
    ll ans = 0;
    if (x <= mid) ans += query(ls[u], ls[v], l, mid, x, y);
    if (y > mid) ans += query(rs[u], rs[v], mid + 1, r, x, y);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> q = {1};  // 树可能有 30 万层，不用递归，一层一层地走
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (int v : g[u])
            if (v != fa[u]) fa[v] = u, dep[v] = dep[u] + 1, q.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) sz[q[i]]++, sz[fa[q[i]]] += sz[q[i]];  // 下面的先算好
    dfn[1] = 1;
    for (int u : q) {
        id[dfn[u]] = u;
        int next = dfn[u] + 1;  // 走完自己，再走一个一个孩子。每个孩子的子树，占连续的 sz 个
        for (int v : g[u])
            if (v != fa[u]) dfn[v] = next, next += sz[v];
    }
    for (int i = 1; i <= n; i++) root[i] = add(root[i - 1], 0, n, dep[id[i]], sz[id[i]] - 1);
    while (m--) {
        int a, k;
        cin >> a >> k;
        ll ans = (ll)min(k, dep[a]) * (sz[a] - 1);  // b 在 a 上面：min(k, dep[a]) 个，c 随便选
        // b 在 a 下面：深度最多比 a 大 k。c 是 b 下面的随便哪个，有 sz[b] - 1 个
        ans += query(root[dfn[a] - 1], root[dfn[a] + sz[a] - 1], 0, n, dep[a] + 1, dep[a] + k);
        cout << ans << "\n";
    }
    return 0;
}
