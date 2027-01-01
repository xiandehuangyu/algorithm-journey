// n 个村庄，m 条消息：a b c d w 表示，a～b 里的每个村庄，和 c～d 里的每个村庄，中间都有一条路，来回都要花 w。
// 有 k 次机会，走一条路的时候可以不花钱。从 1 号走到 n 号，最少花多少？走不到，打印 CreationAugust is a sb!
// 对应原库：class195/Code03_Road1.java、class195/Code03_Road2.java
// 测试链接：https://acm.hdu.edu.cn/showproblem.php?pid=5669
//
// 输入：第一行有几组。每组第一行 n（最大 5 万）、m（最大 10 万）、k（1～10）；
//       后面 m 行，每行 a b c d w（w 最大 1000）
// 输出：每组打印一行
// 样例输入：
// 2
// 5 3 1
// 1 2 4 4 8
// 4 4 3 3 5
// 3 3 5 5 6
// 4 1 2
// 1 2 3 3 1
// 样例输出：
// 11
// CreationAugust is a sb!

#include <bits/stdc++.h>
using namespace std;

const int N = 50005, M = 100005, T = N * 3 + M * 2;

int n, m, k;
int ls[T], rs[T], tot;
vector<pair<int, int>> g[T];
int dist[T][11];  // dist[u][f]：走到 u，已经用了 f 次机会，最少花多少

// 下面四个函数，和 01_legacy.cpp 里一模一样
int buildOut(int l, int r) {
    if (l == r) return l;
    int i = ++tot, mid = (l + r) / 2;
    ls[i] = buildOut(l, mid);
    rs[i] = buildOut(mid + 1, r);
    g[ls[i]].push_back({i, 0});
    g[rs[i]].push_back({i, 0});
    return i;
}

int buildIn(int l, int r) {
    if (l == r) return l;
    int i = ++tot, mid = (l + r) / 2;
    ls[i] = buildIn(l, mid);
    rs[i] = buildIn(mid + 1, r);
    g[i].push_back({ls[i], 0});
    g[i].push_back({rs[i], 0});
    return i;
}

void rangeTo(int i, int l, int r, int x, int y, int v, int w) {
    if (x <= l && r <= y) {
        g[i].push_back({v, w});
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) rangeTo(ls[i], l, mid, x, y, v, w);
    if (y > mid) rangeTo(rs[i], mid + 1, r, x, y, v, w);
}

void toRange(int i, int l, int r, int x, int y, int v, int w) {
    if (x <= l && r <= y) {
        g[v].push_back({i, w});
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) toRange(ls[i], l, mid, x, y, v, w);
    if (y > mid) toRange(rs[i], mid + 1, r, x, y, v, w);
}

// 从 1 号到 n 号最少花多少，走不到就是 -1
int solve() {
    for (int i = 1; i <= tot; i++) fill(dist[i], dist[i] + k + 1, INT_MAX);
    // {花了多少, 在哪个点, 用了几次机会}
    priority_queue<array<int, 3>, vector<array<int, 3>>, greater<array<int, 3>>> pq;
    dist[1][0] = 0;
    pq.push({0, 1, 0});
    while (!pq.empty()) {
        auto [d, u, f] = pq.top();
        pq.pop();
        if (d > dist[u][f]) continue;
        if (u == n) return d;  // 第一次取出 n，就是最便宜的，不管用了几次机会
        for (auto [v, w] : g[u]) {
            if (d + w < dist[v][f]) {
                dist[v][f] = d + w;
                pq.push({d + w, v, f});
            }
            // 本来就不花钱的边，是在格子里上上下下，用机会就浪费了
            if (w > 0 && f < k && d < dist[v][f + 1]) {
                dist[v][f + 1] = d;
                pq.push({d, v, f + 1});
            }
        }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> m >> k;
        tot = n;
        int outRoot = buildOut(1, n), inRoot = buildIn(1, n);
        while (m--) {
            int a, b, c, d, w;
            cin >> a >> b >> c >> d >> w;
            for (int i = 0; i < 2; i++) {  // 来回各一个中转站
                int hub = ++tot;
                rangeTo(outRoot, 1, n, a, b, hub, 0);
                toRange(inRoot, 1, n, c, d, hub, w);  // 一条路的钱，全都在这一步花，用一次机会正好免掉
                swap(a, c);
                swap(b, d);
            }
        }
        int ans = solve();
        if (ans == -1) cout << "CreationAugust is a sb!\n";
        else cout << ans << "\n";
        for (int i = 1; i <= tot; i++) g[i].clear();  // 有很多组，做完要清空
    }
    return 0;
}
