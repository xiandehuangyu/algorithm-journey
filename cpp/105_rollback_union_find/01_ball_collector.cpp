// 一棵 n 个点的树，每个点上有两个球，写着 a 和 b。对每个点 v（从 2 到 n）：
// 从 1 号点走到 v，路上每个点（头尾都算）从两个球里拿一个，最多能拿到几种不一样的数？
// 对应原库：class165/Code02_UndoUnionFind1.java、class165/Code02_UndoUnionFind2.java
// 测试链接：https://www.luogu.com.cn/problem/AT_abc302_h
// 测试链接：https://atcoder.jp/contests/abc302/tasks/abc302_h
//
// 输入：第一行 n（最大 20 万）；下面 n 行，每行 a、b（在 1 到 n 之间）；后面 n - 1 行，每行一条边
// 输出：一行 n - 1 个数，v 是 2 到 n 的答案
// 样例输入：
// 4
// 1 2
// 2 3
// 3 1
// 1 2
// 1 2
// 2 3
// 3 4
// 样例输出：
// 2 3 3

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int n, a[N], b[N], fa[N], ans[N];
vector<int> g[N];

int f[N], sz[N], num[N];    // 上一级是谁；这一堆有几个数；这一堆有几条边
int total;                  // 现在最多能拿到几种
vector<pair<int, int>> st;  // 每加一条边记一次：谁挂到了别人下面，加之前的 total 是几

int find(int x) {
    while (f[x] != x) x = f[x];  // 不做路径压缩。压缩一次要改很多个，退回去就麻烦了
    return x;
}

// 走进一个点，要在 p 和 q 里挑一个，就是在 p 和 q 之间连一条边
void add(int p, int q) {
    int x = find(p), y = find(q);
    if (sz[x] < sz[y]) swap(x, y);  // 小的挂到大的下面，这样往上找，最多走十几步
    st.push_back({y, total});
    if (num[x] < sz[x] || num[y] < sz[y]) total++;  // 有一堆还差一个，就能多拿一种。全都满了，就白来了
    if (x != y) f[y] = x, sz[x] += sz[y], num[x] += num[y];
    num[x]++;
}

// 最后加的那条边，当它没有来过
void undo() {
    auto [y, old] = st.back();
    st.pop_back();
    int x = f[y];  // y 挂在 x 下面。那次要是没有合并，y 自己就是头，x 和 y 就是同一个
    num[x]--;
    if (x != y) f[y] = y, sz[x] -= sz[y], num[x] -= num[y];  // 当时加上去多少，现在就减掉多少
    total = old;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i] >> b[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    vector<int> go = {1};  // 接下来要去的点。树可能有 20 万层，不用递归
    while (!go.empty()) {
        int u = go.back();
        go.pop_back();
        if (u == 0) {
            undo();
            continue;
        }
        add(a[u], b[u]);
        ans[u] = total;
        go.push_back(0);  // 0 就是退回去。先放在孩子的下面，孩子都走完了，才会轮到它
        for (int v : g[u])
            if (v != fa[u]) fa[v] = u, go.push_back(v);
    }
    for (int i = 2; i <= n; i++) cout << ans[i] << (i < n ? " " : "\n");
    return 0;
}
