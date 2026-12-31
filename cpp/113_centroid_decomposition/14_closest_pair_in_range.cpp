// 一棵有 n 个点的树，边有长度。问 q 次：编号在 l 到 r 之间的点里，离得最近的两个，隔多远？
// 对应原库：class184/Code06_TreeDistance1.java、class184/Code06_TreeDistance2.java
// 测试链接：https://www.luogu.com.cn/problem/P9678
//
// 输入：第一行 n（最大 20 万）；后面 n - 1 行，每行 x y w（1 <= w <= 10^9）；
//       再一行 q（最大 100 万）；再 q 行，每行 l r
// 输出：每次问一行，l 和 r 一样就是 -1
// 样例输入：
// 5
// 1 2 5
// 1 3 3
// 1 4 4
// 3 5 2
// 5
// 1 1
// 1 4
// 2 4
// 3 4
// 2 5
// 样例输出：
// -1
// 3
// 7
// 7
// 2

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 200005;
const ll INF = 1e18;

int n;
int siz[N], fa[N], q[N], st[N];
ll dis[N];
bool del[N];
vector<pair<int, int>> g[N];
vector<pair<int, ll>> keep[N];  // keep[r]：留下的点对，右边是 r，左边是谁，隔多远
vector<pair<int, int>> ask[N];  // ask[r]：右边是 r 的问题，左边是几，是第几个问题
ll tr[N];                       // 树状数组，问的是从 l 到最后，最小的数

void add(int i, ll x) {
    for (; i > 0; i -= i & -i) tr[i] = min(tr[i], x);
}

ll least(int i) {
    ll res = INF;
    for (; i <= n; i += i & -i) res = min(res, tr[i]);
    return res;
}

int walk(int s, int p, ll d) {
    int len = 0;
    q[len++] = s, fa[s] = p, dis[s] = d;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (auto [v, w] : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dis[v] = dis[u] + w;
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s) {
    int len = walk(s, 0, 0);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

void solve(int s) {
    int c = centroid(s);
    del[c] = true;
    int len = walk(c, 0, 0), top = 0;
    sort(q, q + len);  // 按编号从小到大
    // 每个点，只和左边最近的、右边最近的，不比自己离 c 更远的配成一对。单调栈里，离 c 的距离从下往上越来越大
    for (int i = 0; i < len; i++) {
        int u = q[i];
        while (top && dis[st[top]] >= dis[u]) {  // u 是 st[top] 右边最近的
            keep[u].push_back({st[top], dis[st[top]] + dis[u]});
            top--;
        }
        if (top) keep[u].push_back({st[top], dis[st[top]] + dis[u]});  // st[top] 是 u 左边最近的
        st[++top] = u;
    }
    for (auto [v, w] : g[c])
        if (!del[v]) solve(v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    solve(1);
    int m;
    cin >> m;
    for (int i = 0; i < m; i++) {
        int l, r;
        cin >> l >> r;
        ask[r].push_back({l, i});
    }
    vector<ll> ans(m);
    fill(tr, tr + n + 1, INF);
    for (int r = 1; r <= n; r++) {  // 右边从小到大，走到 r，右边不超过 r 的点对都放进去了
        for (auto [l, d] : keep[r]) add(l, d);
        for (auto [l, i] : ask[r]) ans[i] = l == r ? -1 : least(l);
    }
    for (ll x : ans) cout << x << "\n";
    return 0;
}
