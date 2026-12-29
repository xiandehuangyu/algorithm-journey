// 一张连着的图，有 n 个点、m 条边，每条边有长度和海拔。家在 1 号点。
// 每天从 v 出发，水位是 p，海拔不超过 p 的边都有积水。一开始开车，车不能走有积水的边。
// 可以在随便哪个点下车，然后一直走路，走路什么边都能走。走路最少要走多远，才能回家？
// 对应原库：class164/Code04_Journey1.java、class164/Code04_Journey2.java
// 测试链接：https://www.luogu.com.cn/problem/P4768
//
// 输入：第一行 t（最大 3），有几组数据；每组第一行 n（最大 20 万）、m（最大 40 万）；
//       下面 m 行，每行 u、v、l、a，两头、长度（最大 10^4）、海拔（1 到 10^9）；
//       然后一行 q（最大 40 万）、k（0 或者 1）、s（最大 10^9）；下面 q 行，每行 v0、p0。
//       设上一天的答案是 last（第一天是 0），
//       真正的 v 是 (v0 + k * last - 1) % n + 1，真正的 p 是 (p0 + k * last) % (s + 1)
// 输出：每天一行
// 样例输入：
// 1
// 5 5
// 1 2 1 2
// 2 3 1 2
// 4 3 1 2
// 5 3 1 2
// 1 5 2 1
// 4 1 3
// 5 1
// 5 2
// 2 0
// 4 0
// 样例输出：
// 0
// 2
// 3
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 400005, M = 400005, H = 18;
struct Edge {
    int u, v, l, a;
} e[M];
int n, m, cnt;
vector<pair<int, int>> g[N];
int f[N], w[N];
int home[N];  // home[x]：x 的子树里，离家最近的叶子有多远。x 是叶子，就是自己离家多远
int to[N][H];

int find(int x) {
    while (f[x] != x) x = f[x] = f[f[x]];
    return x;
}

void dijkstra() {  // 每个点走路回家，最少多远。和第 45 章一样
    for (int i = 1; i <= n; i++) g[i].clear(), home[i] = INT_MAX;
    for (int i = 1; i <= m; i++) {
        g[e[i].u].push_back({e[i].v, e[i].l});
        g[e[i].v].push_back({e[i].u, e[i].l});
    }
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    home[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > home[u]) continue;
        for (auto [v, l] : g[u])
            if (d + l < home[v]) {
                home[v] = d + l;
                pq.push({home[v], v});
            }
    }
}

void build() {
    // 车只能走海拔高的，所以从高到低加
    sort(e + 1, e + m + 1, [](const Edge& x, const Edge& y) { return x.a > y.a; });
    for (int i = 1; i <= 2 * n; i++) f[i] = i, to[i][0] = 0;  // 有好几组数据，上一组留下的父亲要清掉
    cnt = n;
    for (int i = 1; i <= m; i++) {
        int a = find(e[i].u), b = find(e[i].v);
        if (a == b) continue;
        cnt++;
        f[a] = f[b] = cnt;
        to[a][0] = to[b][0] = cnt;
        w[cnt] = e[i].a;
        home[cnt] = min(home[a], home[b]);  // 两堆里，离家更近的那个
    }
    for (int x = cnt; x >= 1; x--)
        for (int p = 1; p < H; p++) to[x][p] = to[to[x][p - 1]][p - 1];
}

// 水位是 limit，从 x 开车，能到的点是谁的叶子
int jump(int x, int limit) {
    for (int p = H - 1; p >= 0; p--)
        if (to[x][p] && w[to[x][p]] > limit) x = to[x][p];  // 比水位高，没有积水，才能开过去
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> m;
        for (int i = 1; i <= m; i++) cin >> e[i].u >> e[i].v >> e[i].l >> e[i].a;
        dijkstra();
        build();
        int q, k, s;
        long long last = 0;  // 最大有 20 亿，再加上 p0 就超过 int 了
        cin >> q >> k >> s;
        while (q--) {
            int v, p;
            cin >> v >> p;
            v = (v + k * last - 1) % n + 1;
            p = (p + k * last) % (s + 1);
            last = home[jump(v, p)];  // 开车能到的地方里，挑离家最近的下车
            cout << last << "\n";
        }
    }
    return 0;
}
