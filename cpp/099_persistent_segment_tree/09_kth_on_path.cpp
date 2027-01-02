// 一棵树有 n 个点，每个点有一个数。m 次问：从 u 走到 v 的路上（两头都算），第 k 小的数是几？
// 每次的 u 要自己算出来：给的是 p，那么 u 是 p 异或上一次的答案（一开始是 0）
// 对应原库：class158/Code04_CountOnTree1.java、class158/Code04_CountOnTree2.java
// 测试链接：https://www.luogu.com.cn/problem/P2633
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数，每个数在 1 到 2^31 - 1 之间；
//       后面 n - 1 行，每行两个点，之间有一条边；
//       再 m 行，每行 p、v、k
// 输出：每次问，打印一行
// 样例输入：
// 8 5
// 105 2 9 3 8 5 7 7
// 1 2
// 1 3
// 1 4
// 3 5
// 3 6
// 3 7
// 4 8
// 2 5 1
// 0 5 2
// 10 5 3
// 11 5 4
// 110 8 2
// 样例输出：
// 2
// 8
// 9
// 105
// 7

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, H = 17, T = N * 18;  // 往上最多走 99999 步，比 2 的 17 次方小；每个点最多新建 18 个

int a[N];
vector<int> g[N];
int to[N][H], dep[N];           // to[u][p]：从 u 往上走 2 的 p 次方步，到哪里
int root[N];                    // root[u]：从根走到 u，路上的数都放进去的树
int ls[T], rs[T], cnt[T], tot;  // 和 02 一样

int add(int i, int l, int r, int x) {
    int j = ++tot;
    ls[j] = ls[i], rs[j] = rs[i], cnt[j] = cnt[i] + 1;
    if (l == r) return j;
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = add(ls[i], l, mid, x);
    else rs[j] = add(rs[i], mid + 1, r, x);
    return j;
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

// u、v 两棵加起来，减去 x、y 两棵，第 k 小的是谁。四棵树一起往下走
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
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> b(a + 1, a + n + 1);
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    int s = b.size();
    vector<int> q = {1};  // 从根开始，一层一层地走。走到 u 的时候，父亲的树已经有了
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i], x = lower_bound(b.begin(), b.end(), a[u]) - b.begin() + 1;
        root[u] = add(root[to[u][0]], 1, s, x);  // 在父亲的树上，多放一个自己
        for (int p = 1; p < H; p++) to[u][p] = to[to[u][p - 1]][p - 1];
        for (int v : g[u])
            if (v != to[u][0]) {
                to[v][0] = u;
                dep[v] = dep[u] + 1;
                q.push_back(v);
            }
    }
    int last = 0;
    while (m--) {
        int u, v, k;
        cin >> u >> v >> k;
        u ^= last;
        int x = lca(u, v);
        // 根到 x 的路算了两次。x 自己要留一次，所以一次减到 x，一次减到 x 的父亲
        last = b[kth(root[u], root[v], root[x], root[to[x][0]], 1, s, k) - 1];
        cout << last << "\n";
    }
    return 0;
}
