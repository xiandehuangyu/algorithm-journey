// 一棵树有 n 个点，每个点有一个数。q 次操作：改掉一个点的数；或者问从 u 走到 v 的路上（两头都算），第 k 大的数是几
// 对应原库：class160/Code07_NetworkManagement1.java、class160/Code07_NetworkManagement2.java
// 测试链接：https://www.luogu.com.cn/problem/P4175
//
// 输入：第一行 n、q（最大都是 80000）；第二行 n 个数，都比 10^8 小；后面 n - 1 行，每行两个点，之间有一条边；
//       再 q 行，每行三个数 k、u、v：k 是 0，就把点 u 的数改成 v；k 比 0 大，就问从 u 走到 v，第 k 大的数
// 输出：每次问，打印一行。路上不够 k 个点，打印 invalid request!
// 样例输入：
// 5 5
// 5 1 2 3 4
// 3 1
// 2 1
// 4 3
// 5 3
// 2 4 5
// 0 1 2
// 2 2 3
// 2 1 4
// 3 3 5
// 样例输出：
// 3
// 2
// 2
// invalid request!

#include <bits/stdc++.h>
using namespace std;

const int N = 80005, H = 17, T = 36000000;

int n, q, s;
int a[N];
vector<int> g[N];
int to[N][H], dep[N];  // to[u][p]：从 u 往上走 2 的 p 次方步，走到哪里
int sz[N], dfn[N];     // sz[u]：u 的子树有几个点；dfn[u]：第几个走到 u
int root[N];           // 外面是树状数组，管的是第几个走到的；里面是线段树，管数值
int ls[T], rs[T], cnt[T], tot;

void innerAdd(int& i, int l, int r, int x, int v) {
    if (!i) i = ++tot;
    cnt[i] += v;
    if (l == r) return;
    int mid = (l + r) / 2;
    if (x <= mid) innerAdd(ls[i], l, mid, x, v);
    else innerAdd(rs[i], mid + 1, r, x, v);
}

// 点 u 的数是第 x 小的数值，多了 v 个。从根走到 u 子树里的每个点，都会路过 u，所以整棵子树都要加
// 子树是连续的一段：从 dfn[u] 开始加上，到子树后面的那一个，再减掉
void change(int u, int x, int v) {
    for (int p = dfn[u]; p <= n; p += p & -p) innerAdd(root[p], 1, s, x, v);
    for (int p = dfn[u] + sz[u]; p <= n; p += p & -p) innerAdd(root[p], 1, s, x, -v);
}

int at[80], sg[80], num;

// 从根走到 u 的路上，要用到哪几棵树。u 是 0 的时候，一棵都没有
void pick(int u, int v) {
    for (int p = dfn[u]; p; p -= p & -p) at[num] = root[p], sg[num++] = v;
}

int kth(int k) {
    int l = 1, r = s;
    while (l < r) {
        int mid = (l + r) / 2, c = 0;
        for (int i = 0; i < num; i++) c += sg[i] * cnt[ls[at[i]]];
        if (k <= c) {
            for (int i = 0; i < num; i++) at[i] = ls[at[i]];
            r = mid;
        } else {
            for (int i = 0; i < num; i++) at[i] = rs[at[i]];
            k -= c, l = mid + 1;
        }
    }
    return l;
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int p = 0; p < H; p++)
        if ((dep[u] - dep[v]) >> p & 1) u = to[u][p];
    if (u == v) return u;
    for (int p = H - 1; p >= 0; p--)
        if (to[u][p] != to[v][p]) u = to[u][p], v = to[v][p];
    return to[u][0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    vector<int> b;
    for (int i = 1; i <= n; i++) cin >> a[i], b.push_back(a[i]);
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<array<int, 3>> op(q);
    for (auto& [k, u, v] : op) {
        cin >> k >> u >> v;
        if (k == 0) b.push_back(v);
    }
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    s = b.size();
    auto id = [&](int x) { return int(lower_bound(b.begin(), b.end(), x) - b.begin()) + 1; };

    vector<int> order = {1};  // 一层一层地走，算出父亲和深度
    dep[1] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int p = 1; p < H; p++) to[u][p] = to[to[u][p - 1]][p - 1];
        for (int v : g[u])
            if (v != to[u][0]) to[v][0] = u, dep[v] = dep[u] + 1, order.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) sz[order[i]]++, sz[to[order[i]][0]] += sz[order[i]];
    dfn[1] = 1;
    for (int u : order) {
        int next = dfn[u] + 1;
        for (int v : g[u])
            if (v != to[u][0]) dfn[v] = next, next += sz[v];
    }
    for (int u = 1; u <= n; u++) a[u] = id(a[u]), change(u, a[u], 1);

    for (auto [k, u, v] : op) {
        if (k == 0) {
            change(u, a[u], -1);
            a[u] = id(v);
            change(u, a[u], 1);
            continue;
        }
        int x = lca(u, v), c = dep[u] + dep[v] - 2 * dep[x] + 1;  // 路上一共有几个点
        if (c < k) {
            cout << "invalid request!\n";
            continue;
        }
        num = 0;
        pick(u, 1), pick(v, 1), pick(x, -1), pick(to[x][0], -1);  // 第 99 章题目 9 的办法
        cout << b[kth(c - k + 1) - 1] << "\n";                    // 第 k 大，就是第 c - k + 1 小
    }
    return 0;
}
