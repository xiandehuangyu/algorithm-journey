// 一棵有 n 个点的树，每条边有一种颜色，每种颜色有一个分数，可以是负的。
// 一条路上，颜色一样、又挨在一起的边，算一段，这种颜色的分数只加一次。
// 所有 L 条边到 R 条边的路里，分数最大是多少？
// 对应原库：class184/Code02_Difficult1.java、class184/Code02_Difficult2.java
// 测试链接：https://www.luogu.com.cn/problem/P3714
//
// 输入：第一行 n m L R（n、m 最大 20 万，1 <= L <= R <= n）；第二行 m 个数，每种颜色的分数（-1 万到 1 万）；
//       后面 n - 1 行，每行 x y k：x 和 y 之间有一条边，是第 k 种颜色。至少有一条路满足要求
// 输出：最大的分数
// 样例输入：
// 8 4 3 4
// -7 9 6 1
// 1 2 1
// 1 3 2
// 1 4 1
// 2 5 1
// 5 6 2
// 3 7 1
// 3 8 3
// 样例输出：
// 11

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 200005;
const ll INF = 1e18;

int n, m, L, R, val[N];
ll ans = -INF;
int siz[N], fa[N], q[N];
int dep[N], last[N];  // 走了几条边，最后一条边是什么颜色
ll sum[N];            // 从 c 走过来，一共几分
bool del[N];
vector<pair<int, int>> g[N];  // 颜色，连着谁。颜色放在前面，排好序就是按颜色分好了

// 线段树，第 e 个位置放：离 c 有 e 条边的点里，分数最大的。没有就是 -INF
struct Tree {
    ll mx[N << 2];

    void change(int i, int l, int r, int x, ll v) {  // 第 x 个位置，和 v 比，留下大的
        mx[i] = max(mx[i], v);
        if (l == r) return;
        int mid = (l + r) >> 1;
        if (x <= mid) change(i << 1, l, mid, x, v);
        else change(i << 1 | 1, mid + 1, r, x, v);
    }

    ll query(int i, int l, int r, int x, int y) {
        if (x <= l && r <= y) return mx[i];
        int mid = (l + r) >> 1;
        ll res = -INF;
        if (x <= mid) res = max(res, query(i << 1, l, mid, x, y));
        if (y > mid) res = max(res, query(i << 1 | 1, mid + 1, r, x, y));
        return res;
    }

    void clear(int i, int l, int r) {  // 全部变回 -INF
        if (mx[i] == -INF) return;     // 这一段没有放过东西，不用往下走。所以放过几个，就只花几份时间
        mx[i] = -INF;
        if (l == r) return;
        int mid = (l + r) >> 1;
        clear(i << 1, l, mid);
        clear(i << 1 | 1, mid + 1, r);
    }
} other, same;  // 前面走过的点：other 里，从 c 出去的那条边，和现在这一边颜色不同；same 里颜色相同

int walk(int s, int p, int e, int k, ll x) {
    int len = 0;
    q[len++] = s, fa[s] = p, dep[s] = e, last[s] = k, sum[s] = x;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (auto [col, v] : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dep[v] = dep[u] + 1, last[v] = col;
            sum[v] = sum[u] + (col == last[u] ? 0 : val[col]);  // 和上一条边颜色一样，还是同一段
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s) {
    int len = walk(s, 0, 0, 0, 0);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

void solve(int s) {
    int c = centroid(s), before = 0;  // before：上一边是什么颜色
    del[c] = true;
    other.change(1, 0, n, 0, 0);  // c 自己，0 条边，0 分
    vector<pair<int, ll>> now;    // 和现在这一边颜色相同的，走过哪些点：几条边，几分
    for (auto [col, v] : g[c]) {
        if (del[v]) continue;
        if (col != before) {  // 换了一种颜色，same 里的对后面来说，都是颜色不同的了
            for (auto [e, x] : now) other.change(1, 0, n, e, x);
            same.clear(1, 0, n);
            now.clear();
            before = col;
        }
        int len = walk(v, c, 1, col, val[col]);
        for (int i = 0; i < len; i++) {  // 先问：另一半要有 L - e 到 R - e 条边
            int u = q[i], e = dep[u];
            if (e > R) break;  // 一层一层走的，后面的只会更远
            int l = max(0, L - e), r = R - e;
            ans = max(ans, sum[u] + other.query(1, 0, n, l, r));
            // 两半在 c 这里接上，颜色一样，是同一段，分数加了两次，减掉一次
            ans = max(ans, sum[u] + same.query(1, 0, n, l, r) - val[col]);
        }
        for (int i = 0; i < len; i++) {  // 再放
            int u = q[i];
            same.change(1, 0, n, dep[u], sum[u]);
            now.push_back({dep[u], sum[u]});
        }
    }
    other.clear(1, 0, n);
    same.clear(1, 0, n);
    for (auto [col, v] : g[c])
        if (!del[v]) solve(v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> L >> R;
    for (int i = 1; i <= m; i++) cin >> val[i];
    for (int i = 1; i < n; i++) {
        int x, y, k;
        cin >> x >> y >> k;
        g[x].push_back({k, y});
        g[y].push_back({k, x});
    }
    for (int i = 1; i <= n; i++) sort(g[i].begin(), g[i].end());  // 颜色相同的挨在一起。只排这一次
    fill(other.mx, other.mx + (N << 2), -INF);
    fill(same.mx, same.mx + (N << 2), -INF);
    solve(1);
    cout << ans << "\n";
    return 0;
}
