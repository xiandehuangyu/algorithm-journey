// 一棵树，每个点有一种糖果。第 x 种糖果的美味是 V[x]，第 i 次吃到同一种糖果的新奇是 W[i]
// 第 i 次吃到第 x 种糖果，开心就多了 V[x] × W[i]
// m 件事：把第 u 个点的糖果换成第 c 种；或者问，从 u 走到 v，每个点吃一颗，一共有多开心
// 对应原库：class177/Code08_CandyPark1.java、class177/Code08_CandyPark2.java
// 测试链接：https://www.luogu.com.cn/problem/P4074
//
// 输入：第一行 n、k、m（最大都是 10^5）：n 个点，k 种糖果，m 件事；第二行 k 个数，V；第三行 n 个数，W；
//       后面 n - 1 行，每行一条边；然后一行 n 个数，每个点是第几种糖果；再后面 m 行，有两种：
//       0 u c：第 u 个点换成第 c 种
//       1 u v：问从 u 走到 v
//       V 和 W 都在 1 到 10^6 之间
// 输出：每问一行，一共有多开心
// 样例输入：
// 4 3 5
// 1 9 2
// 7 6 5 1
// 2 3
// 3 1
// 3 4
// 1 2 3 2
// 1 1 2
// 1 4 2
// 0 2 1
// 1 1 2
// 1 4 2
// 样例输出：
// 84
// 131
// 27
// 84

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, H = 17;

int n, k, m, B;
int V[N], W[N], a[N];
vector<int> g[N];
int up[H][N], sz[N], in[N], out[N], at[2 * N];
struct Ask {
    int l, r, t, c, id;  // t：已经换过几次糖果了；c：最近公共祖先
} q[N];
struct Change {
    int u, x;  // 第 u 个点，要换成 x。换完以后，x 里放的是换下来的
} ch[N];
int qs, cs;
bool on[N];
int cnt[N];
long long sum, ans[N];

void prepare() {
    vector<int> order = {1};
    up[0][1] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : g[u])
            if (v != up[0][u]) up[0][v] = u, order.push_back(v);
    }
    for (int j = 1; j < H; j++)
        for (int u = 1; u <= n; u++) up[j][u] = up[j - 1][up[j - 1][u]];
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        sz[u]++;
        if (u != 1) sz[up[0][u]] += sz[u];
    }
    in[1] = 1;
    for (int u : order) {
        out[u] = in[u] + 2 * sz[u] - 1;
        at[in[u]] = at[out[u]] = u;
        int t = in[u] + 1;
        for (int v : g[u])
            if (v != up[0][u]) in[v] = t, t += 2 * sz[v];
    }
}

bool inside(int u, int v) { return in[u] <= in[v] && out[v] <= out[u]; }

int lca(int u, int v) {
    if (inside(u, v)) return u;
    for (int j = H - 1; j >= 0; j--)
        if (!inside(up[j][u], v)) u = up[j][u];
    return up[0][u];
}

void flip(int u) {
    int x = a[u];
    if (on[u]) sum -= (long long)V[x] * W[cnt[x]--];
    else sum += (long long)V[x] * W[++cnt[x]];
    on[u] = !on[u];
}

// 第 i 次换糖果，或者退回去。在窗口里的，先拿出去，换好了再放进来
void change(int i) {
    auto& [u, x] = ch[i];
    bool have = on[u];
    if (have) flip(u);
    swap(a[u], x);
    if (have) flip(u);
}

bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    s = x.r / B, t = y.r / B;
    if (s != t) return s < t;
    return s % 2 ? x.t > y.t : x.t < y.t;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k >> m;
    for (int i = 1; i <= k; i++) cin >> V[i];
    for (int i = 1; i <= n; i++) cin >> W[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) cin >> a[i];
    prepare();
    while (m--) {
        int op, u, v;
        cin >> op >> u >> v;
        if (op == 0) {
            ch[++cs] = {u, v};
            continue;
        }
        if (in[u] > in[v]) swap(u, v);
        int c = lca(u, v);
        q[qs] = {c == u ? in[u] + 1 : out[u], in[v], cs, c, qs}, qs++;
    }
    B = max(1, int(pow(2 * n, 2.0 / 3)));
    sort(q, q + qs, before);
    int l = 1, r = 0, t = 0;
    for (int i = 0; i < qs; i++) {
        auto [x, y, z, c, id] = q[i];
        while (l > x) flip(at[--l]);
        while (r < y) flip(at[++r]);
        while (l < x) flip(at[l++]);
        while (r > y) flip(at[r--]);
        while (t < z) change(++t);
        while (t > z) change(t--);
        flip(c);
        ans[id] = sum;
        flip(c);
    }
    for (int i = 0; i < qs; i++) cout << ans[i] << "\n";
    return 0;
}
