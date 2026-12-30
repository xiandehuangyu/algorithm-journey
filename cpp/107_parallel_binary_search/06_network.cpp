// 一棵树有 n 个点。m 件事，按先后发生，一共三种：
//   来了一个请求，占着从 a 走到 b 的路，重要度是 v；第 t 件事来的那个请求，结束了；
//   点 x 坏了，问：现在还没有结束的、又不经过 x 的请求里，重要度最大是多少？（问完就修好，不影响后面）
// 对应原库：class169/Code03_Network1.java、class169/Code03_Network2.java
// 测试链接：https://www.luogu.com.cn/problem/P3250
//
// 输入：第一行 n（最大 10^5）、m（最大 2 × 10^5）；后面 n - 1 行，每行两个点，之间有一条边；
//       再 m 行，每行一件事：0 a b v 是来了（v 在 1 到 10^9 之间，a 和 b 可以一样），1 t 是结束了，2 x 是坏了
// 输出：每次点坏了，打印一行。没有这样的请求，打印 -1
// 样例输入：
// 5 8
// 1 2
// 1 3
// 2 4
// 2 5
// 2 1
// 0 4 5 3
// 0 4 3 5
// 2 1
// 2 2
// 2 5
// 1 2
// 2 1
// 样例输出：
// -1
// 3
// -1
// 5
// -1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, M = 200005, H = 17, V = 1000000000;

int n, m;
vector<int> g[N];
int to[N][H], dep[N], sz[N], dfn[N];  // dfn[u]：第几个走到 u。u 的子树是连续的 sz[u] 个
struct Event {
    int op, x, y, v, z;  // op 是 1：来了；op 是 -1：结束了。从 x 走到 y，重要度 v，最近公共祖先是 z
} e[M];                  // op 是 0：点 x 坏了
int ans[M];
int t[N];

void add(int p, int v) {
    if (!p) return;  // 根上面没有点
    for (; p <= n; p += p & -p) t[p] += v;
}

int sum(int p) {
    int s = 0;
    for (; p; p -= p & -p) s += t[p];
    return s;
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    for (int p = 0; p < H; p++)
        if ((dep[a] - dep[b]) >> p & 1) a = to[a][p];
    if (a == b) return a;
    for (int p = H - 1; p >= 0; p--)
        if (to[a][p] != to[b][p]) a = to[a][p], b = to[b][p];
    return to[a][0];
}

// 第 i 件事的那条路上，每个点多了 v 个请求。树上差分：只改四个点，一个点有几个请求，就是它的子树加起来
void path(int i, int v) {
    auto [op, x, y, w, z] = e[i];
    add(dfn[x], v), add(dfn[y], v);
    add(dfn[z], -v), add(dfn[to[z][0]], -v);
}

// q 里有来的、结束的、坏的，按先后排着。来的和结束的，重要度都在 l 到 r 之间；坏的，答案都在 l 到 r 之间
void solve(int l, int r, const vector<int>& q) {
    if (q.empty()) return;
    if (l == r) {
        for (int i : q) ans[i] = l;
        return;
    }
    int mid = (l + r) / 2, all = 0;  // all：重要度比 mid 大的，现在有几个
    vector<int> L, R;
    for (int i : q) {
        int op = e[i].op, x = e[i].x;
        if (op) {
            if (e[i].v > mid) path(i, op), all += op, R.push_back(i);
            else L.push_back(i);
        } else {
            int c = sum(dfn[x] + sz[x] - 1) - sum(dfn[x] - 1);
            if (c == all) L.push_back(i);  // 比 mid 大的全都经过 x，答案不会比 mid 大
            else R.push_back(i);           // 有一个没经过 x，答案一定比 mid 大
        }
    }
    for (int i : R)
        if (e[i].op) path(i, -e[i].op);
    solve(l, mid, L);
    solve(mid + 1, r, R);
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
    vector<int> order = {1};  // 一层一层地走，算出父亲和深度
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
    for (int i = 1; i <= m; i++) {
        int op, a, b, v;
        cin >> op >> a;
        if (op == 0) {
            cin >> b >> v;
            e[i] = {1, a, b, v, lca(a, b)};
        } else if (op == 1) {
            e[i] = e[a], e[i].op = -1;  // 和来的时候是同一条路
        } else {
            e[i] = {0, a, 0, 0, 0};
        }
    }
    vector<int> q(m);
    iota(q.begin(), q.end(), 1);
    solve(0, V, q);  // 0 是假的，意思是一个都没有
    for (int i = 1; i <= m; i++)
        if (e[i].op == 0) cout << (ans[i] ? ans[i] : -1) << "\n";
    return 0;
}
