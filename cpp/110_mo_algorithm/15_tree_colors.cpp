// 一棵树，每个点有一种颜色。问 m 次：从 u 走到 v，经过的点（u 和 v 也算），一共有几种颜色
// 对应原库：class177/Code07_MoOnTree1.java、class177/Code07_MoOnTree2.java
// 测试链接：https://www.luogu.com.cn/problem/SP10707
//
// 输入：第一行 n（最大 4 万）、m（最大 10^5）；第二行 n 个数，每个点的颜色（1 到 2×10^9）；
//       后面 n - 1 行，每行一条边；再后面 m 行，每行 u、v
// 输出：每问一行，有几种
// 样例输入：
// 8 2
// 105 2 9 3 8 5 7 7
// 1 2
// 1 3
// 1 4
// 3 5
// 3 6
// 3 7
// 4 8
// 2 5
// 7 8
// 样例输出：
// 4
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 40005, M = 100005, H = 16;

int n, m, B;
int a[N];
vector<int> g[N];
int up[H][N];       // up[k][u]：从 u 往上走 2^k 步，到哪里。1 号点再往上，还是 1 号点
int sz[N];          // 子树里有几个点
int in[N], out[N];  // 走进 u、走出 u，各写一次，写在第几格
int at[2 * N];      // 每一格写的是谁
struct Ask {
    int l, r, c, id;  // c：最近公共祖先
} q[M];
bool on[N];  // 在不在窗口里
int cnt[N], kind;
int ans[M];

void prepare() {
    vector<int> order = {1};  // 一层一层地走。不用递归：树可能是一条很长的链
    up[0][1] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : g[u])
            if (v != up[0][u]) up[0][v] = u, order.push_back(v);
    }
    for (int k = 1; k < H; k++)
        for (int u = 1; u <= n; u++) up[k][u] = up[k - 1][up[k - 1][u]];
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        sz[u]++;
        if (u != 1) sz[up[0][u]] += sz[u];
    }
    in[1] = 1;
    for (int u : order) {  // 子树里每个点写两次，正好占 2 * sz[u] 格，所以孩子写在哪里，都能直接算出来
        out[u] = in[u] + 2 * sz[u] - 1;
        at[in[u]] = at[out[u]] = u;
        int t = in[u] + 1;
        for (int v : g[u])
            if (v != up[0][u]) in[v] = t, t += 2 * sz[v];
    }
}

// v 在不在 u 的子树里（u 自己也算）
bool inside(int u, int v) { return in[u] <= in[v] && out[v] <= out[u]; }

int lca(int u, int v) {
    if (inside(u, v)) return u;
    for (int k = H - 1; k >= 0; k--)
        if (!inside(up[k][u], v)) u = up[k][u];
    return up[0][u];
}

// 碰到一次放进来，再碰到一次拿出去
void flip(int u) {
    int x = a[u];
    if (on[u]) kind -= --cnt[x] == 0;
    else kind += ++cnt[x] == 1;
    on[u] = !on[u];
}

bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    return s % 2 ? x.r > y.r : x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<int> all(a + 1, a + n + 1);
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    for (int i = 1; i <= n; i++) a[i] = lower_bound(all.begin(), all.end(), a[i]) - all.begin();
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    prepare();
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        if (in[u] > in[v]) swap(u, v);
        int c = lca(u, v);
        // 中间的点正好碰到一次。最近公共祖先碰不到，最后单独加
        q[i] = {c == u ? in[u] + 1 : out[u], in[v], c, i};
    }
    B = max(1, int(2 * n / sqrt(m)));  // 一共有 2n 格
    sort(q, q + m, before);
    int l = 1, r = 0;
    for (int i = 0; i < m; i++) {
        auto [x, y, c, id] = q[i];
        while (l > x) flip(at[--l]);
        while (r < y) flip(at[++r]);
        while (l < x) flip(at[l++]);
        while (r > y) flip(at[r--]);
        flip(c);
        ans[id] = kind;
        flip(c);
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
