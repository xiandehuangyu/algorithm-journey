// 一棵有 n 个点的树，边有长度。要送 m 件货，第 i 件要去 x 号点和 y 号点。
// 选一个点当中心，第 i 件要走的路，是从中心到 x，加上从中心到 y。
// 最远的那一件，最近能是多少？
// 对应原库：class184/Code03_Courier1.java、class184/Code03_Courier2.java
// 测试链接：https://www.luogu.com.cn/problem/P4886
//
// 输入：第一行 n m（最大都是 10 万）；后面 n - 1 行，每行 x y w（1 <= w <= 1000）；再 m 行，每行 x y
// 输出：最远的那一件，要走多远
// 样例输入：
// 3 1
// 1 2 1
// 2 3 1
// 1 3
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, a[N], b[N];
int siz[N], fa[N], q[N];
int dis[N], side[N];  // 离 c 多远，在 c 的哪一边（那一边挨着 c 的是谁），c 自己是 0
bool del[N];
vector<pair<int, int>> g[N];

int centroid(int s) {
    int len = 0;
    q[len++] = s, fa[s] = 0;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (auto [v, w] : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u;
            q[len++] = v;
        }
    }
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

// 每个点离 c 多远。货可能在任何地方，所以拿掉了的点，这里也要走
void measure(int c) {
    int len = 0;
    q[len++] = c, fa[c] = 0, dis[c] = 0, side[c] = 0;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        for (auto [v, w] : g[u]) {
            if (v == fa[u]) continue;
            fa[v] = u, dis[v] = dis[u] + w, side[v] = u == c ? v : side[u];
            q[len++] = v;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    for (int i = 1; i <= m; i++) cin >> a[i] >> b[i];
    int ans = INT_MAX;
    for (int s = 1; s && !del[s];) {  // 中心可能在 s 的那一块里。去过的地方，不用再去
        int c = centroid(s);
        del[c] = true;
        measure(c);
        int far = 0, go = 0;  // 最远的一件走多远；它的两个点在哪一边，不在同一边就是 0
        for (int i = 1; i <= m; i++) {
            int d = dis[a[i]] + dis[b[i]];
            if (d > far) far = d, go = side[a[i]] == side[b[i]] ? side[a[i]] : 0;
        }
        ans = min(ans, far);  // 挪过去可能更近，也可能更远，所以走过的都算上，取最小的
        s = go;               // 只有往那一边挪，最远的这一件才会近一点。是 0 就不用挪了
    }
    cout << ans << "\n";
    return 0;
}
