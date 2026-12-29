// 一片森林，有 n 个点，每个点有一个数。做 t 次操作：在两棵树之间连一条边；问一条路上第 k 小的数
// 每次的 x、y、k，都要先异或上一次的答案（一开始是 0）
// 对应原库：class163/Code07_Forest1.java、class163/Code07_Forest2.java
// 测试链接：https://www.luogu.com.cn/problem/P3302
//
// 输入：第一行是第几个测试点，用不上；第二行 n、m、t（最大都是 8 万）；第三行 n 个数，每个数在 0 到 10^9 之间；
//       后面 m 行，每行两个点，一开始就有一条边；再 t 行，每行一个操作：
//       Q x y k：从 x 走到 y，路上第 k 小的数；L x y：x 和 y 之间连一条边
// 输出：每次问，打印一行
// 样例输入：
// 1
// 8 4 8
// 1 1 2 2 3 3 4 4
// 4 7
// 1 8
// 2 4
// 2 1
// Q 8 7 3
// Q 3 5 1
// Q 10 0 0
// L 5 4
// L 3 2
// L 0 7
// Q 9 2 5
// Q 6 1 6
// 样例输出：
// 2
// 2
// 1
// 4
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 80005, H = 17, W = 18;  // 往上最多走 79999 步，比 2 的 17 次方小；每个点新建 18 个格子
int n, m, t, a[N], s;
vector<int> g[N];
int to[N][H], dep[N];  // to[u][p]：从 u 往上走 2 的 p 次方步，到哪里
int id[N], num[N];     // id[u]：u 在哪棵树里，用根的编号代表；num[x]：x 号树有几个点
int root[N];           // root[u]：从根走到 u，路上的数都放进去的树
int ls[N * W], rs[N * W], cnt[N * W], tot;

int add(int i, int l, int r, int x) {
    int j = tot++;
    ls[j] = ls[i], rs[j] = rs[i], cnt[j] = cnt[i] + 1;
    if (l == r) return j;
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = add(ls[i], l, mid, x);
    else rs[j] = add(rs[i], mid + 1, r, x);
    return j;
}

// 从 x 开始，把 x 那棵树重新走一遍，接到 f 的下面。f 是 0，x 就是根
void hang(int x, int f) {
    int tree = f ? id[f] : x;
    vector<int> order = {x};
    to[x][0] = f;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i], p = to[u][0];
        id[u] = tree, num[tree]++;
        dep[u] = dep[p] + 1;
        for (int j = 1; j < H; j++) to[u][j] = to[to[u][j - 1]][j - 1];
        // u 新建的格子，固定放在第 u * 18 格开始的地方。重新走的时候，旧的没有用了，直接盖掉
        tot = u * W;
        root[u] = add(root[p], 1, s, a[u]);
        for (int v : g[u])
            if (v != p) to[v][0] = u, order.push_back(v);
    }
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

int kth(int u, int v, int x, int y, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) / 2;
    int c = cnt[ls[u]] + cnt[ls[v]] - cnt[ls[x]] - cnt[ls[y]];
    if (k <= c) return kth(ls[u], ls[v], ls[x], ls[y], l, mid, k);
    return kth(rs[u], rs[v], rs[x], rs[y], mid + 1, r, k - c);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int test;
    cin >> test >> n >> m >> t;
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<int> b(a + 1, a + n + 1);
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    s = b.size();
    for (int i = 1; i <= n; i++) a[i] = lower_bound(b.begin(), b.end(), a[i]) - b.begin() + 1;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i = 1; i <= n; i++)
        if (id[i] == 0) hang(i, 0);
    int last = 0;
    while (t--) {
        char op;
        int x, y, k;
        cin >> op >> x >> y;
        x ^= last, y ^= last;
        if (op == 'Q') {
            cin >> k;
            k ^= last;
            int p = lca(x, y);
            last = b[kth(root[x], root[y], root[p], root[to[p][0]], 1, s, k) - 1];
            cout << last << "\n";
        } else {
            if (num[id[x]] > num[id[y]]) swap(x, y);  // 让 x 在小的那棵里：只重新走小的
            g[x].push_back(y);
            g[y].push_back(x);
            hang(x, y);
        }
    }
    return 0;
}
