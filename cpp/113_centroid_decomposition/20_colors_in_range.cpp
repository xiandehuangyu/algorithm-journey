// 一棵有 n 个点的树，每个点有一种颜色。问 m 次，每次互不相干：
// 只留下编号在 l 到 r 之间的点，x 在的那一片连着的点里，有几种颜色？
// 对应原库：class185/Code06_ChengDu1.java、class185/Code06_ChengDu2.java
// 测试链接：https://www.luogu.com.cn/problem/P5311
//
// 输入：第一行 n m（最大都是 10 万）；第二行 n 个颜色（1 到 10 万）；后面 n - 1 行，每行一条边；
//       再 m 行，每行 l r x（l <= x <= r）
// 输出：每次问一行
// 样例输入：
// 5 4
// 1 3 5 3 5
// 1 2
// 2 3
// 3 4
// 4 5
// 1 5 1
// 2 4 3
// 3 4 3
// 1 4 3
// 样例输出：
// 3
// 2
// 2
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

struct Ask {
    int l, r, id;
};

int n, m, col[N], ans[N];
int siz[N], fa[N], q[N];
int lo[N], hi[N];  // 从 c 走到 u，路上最小的编号、最大的编号
bool del[N];
vector<int> g[N];
vector<Ask> ask[N];  // 挂在 x 上的问题
int best[N];         // best[k]：颜色是 k 的，放过的点里，lo 最大是几。0 就是还没有
int tr[N];           // 树状数组：每种颜色，在 best 那一格上放一个 1。问的是从 i 到最后

void add(int i, int x) {
    for (; i > 0; i -= i & -i) tr[i] += x;
}

int count(int i) {  // best 不小于 i 的，有几种颜色
    int res = 0;
    for (; i <= n; i += i & -i) res += tr[i];
    return res;
}

int walk(int s) {
    int len = 0;
    q[len++] = s, fa[s] = 0, lo[s] = hi[s] = s;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (int v : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, lo[v] = min(lo[u], v), hi[v] = max(hi[u], v);
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s) {
    int len = walk(s);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

void solve(int s) {
    int c = centroid(s), len = walk(c);
    del[c] = true;
    vector<Ask> a;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        for (auto& t : ask[u])  // u 能一路走到 c，c 就在 u 的那一片里。第一次碰到，整片都还在这一块里，就在这里答
            if (!ans[t.id] && t.l <= lo[u] && hi[u] <= t.r) a.push_back(t);
    }
    // 要数的是：lo 不小于 l，hi 不超过 r 的点，有几种颜色。按 r 从小到大来答，hi 不超过 r 的先放进去
    sort(a.begin(), a.end(), [](const Ask& x, const Ask& y) { return x.r < y.r; });
    sort(q, q + len, [](int x, int y) { return hi[x] < hi[y]; });
    int k = 0;
    for (auto [l, r, id] : a) {
        for (; k < len && hi[q[k]] <= r; k++) {
            int u = q[k], &b = best[col[u]];
            if (lo[u] > b) add(b, -1), b = lo[u], add(b, 1);  // 一种颜色只留 lo 最大的，它最容易满足
        }
        ans[id] = count(l);
    }
    for (int i = 0; i < k; i++) {  // 放过谁，就把谁的颜色擦掉
        int& b = best[col[q[i]]];
        add(b, -1), b = 0;
    }
    for (int v : g[c])
        if (!del[v]) solve(v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> col[i];
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    for (int i = 1; i <= m; i++) {
        int l, r, x;
        cin >> l >> r >> x;
        ask[x].push_back({l, r, i});
    }
    solve(1);
    for (int i = 1; i <= m; i++) cout << ans[i] << "\n";
    return 0;
}
