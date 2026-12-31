// 一棵有 n 个点的树，边有长度。在两个不同的点之间走，长度正好是 k 的路，最少有几条边？
// 对应原库：class183/Code03_Race1.java、class183/Code03_Race2.java
// 测试链接：https://www.luogu.com.cn/problem/P4149
//
// 输入：第一行 n k（最大 20 万、100 万）；后面 n - 1 行，每行 x y w，w 在 0 到 100 万之间。点从 0 开始编号
// 输出：最少几条边，没有就是 -1
// 样例输入：
// 4 3
// 0 1 1
// 1 2 2
// 1 3 4
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, K = 1000005, INF = 1e9;

int n, k, ans = INF;
int siz[N], fa[N], q[N];
long long dis[N];  // 走了多远。最远有 2000 亿，int 放不下
int dep[N];        // 走了几条边
bool del[N];
vector<pair<int, int>> g[N];
int best[K];  // best[d]：前面走过的点里，离 c 正好是 d 的，最少隔几条边。没有就是 INF

int walk(int s, int p, int d, int e) {
    int len = 0;
    q[len++] = s, fa[s] = p, dis[s] = d, dep[s] = e;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (auto [v, w] : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dis[v] = dis[u] + w, dep[v] = dep[u] + 1;
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s) {
    int len = walk(s, 0, 0, 0);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

void solve(int s) {
    int c = centroid(s);
    del[c] = true;
    vector<int> used = {0};
    best[0] = 0;  // c 自己，一条边都不用走
    for (auto [v, w] : g[c]) {
        if (del[v]) continue;
        int len = walk(v, c, w, 1);
        for (int i = 0; i < len; i++) {  // 先问：这一半走了 dis，另一半要走 k - dis
            int u = q[i];
            if (dis[u] <= k) ans = min(ans, dep[u] + best[k - dis[u]]);
        }
        for (int i = 0; i < len; i++) {  // 再放：一样远的，只留边最少的
            int u = q[i];
            if (dis[u] <= k) best[dis[u]] = min(best[dis[u]], dep[u]), used.push_back(dis[u]);
        }
    }
    for (int d : used) best[d] = INF;
    for (auto [v, w] : g[c])
        if (!del[v]) solve(v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        x++, y++;  // 0 要用来表示"没有父亲"，所以编号都加 1
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    fill(best, best + K, INF);
    solve(1);
    cout << (ans == INF ? -1 : ans) << "\n";
    return 0;
}
