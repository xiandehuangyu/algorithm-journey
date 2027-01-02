// n 座城市，m 条双向的路，每条路有限重，超过就不能走。每次问：一辆货车从 x 到 y，最多能装多重？到不了，就回答 -1
// 对应原库：class119/Code02_Trucking.java
// 测试链接：https://www.luogu.com.cn/problem/P1967
//
// 输入：第一行 n（不到 10000）、m（不到 50000）；下面 m 行，每行 x y z，路的两头和限重（0 到 100000）；
//       然后一行 q（不到 30000）；下面 q 行，每行 x y，保证不一样
// 输出：q 行
// 样例输入：
// 7 8
// 1 2 6
// 1 3 5
// 2 3 3
// 2 4 7
// 3 4 2
// 4 5 9
// 3 5 4
// 6 7 8
// 3
// 5 3
// 5 2
// 1 7
// 样例输出：
// 5
// 7
// -1

#include <bits/stdc++.h>
using namespace std;

const int N = 10005, M = 50005, H = 14;
struct Edge {
    int u, v, w;
} e[M];
int fa[N];
vector<pair<int, int>> g[N];  // 只放留下来的路
int dep[N], to[N][H];
int mn[N][H];  // mn[u][p]：从 u 往上跳 2 的 p 次方步，这一路上最小的限重

int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

void build(int root) {
    vector<int> q = {root};
    dep[root] = 1;
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (int p = 1; p < H; p++) {
            int half = to[u][p - 1];  // 先跳一半，到了 half
            to[u][p] = to[half][p - 1];
            mn[u][p] = min(mn[u][p - 1], mn[half][p - 1]);  // 跳到外面去的，里面的数不对。不要紧，不会用到
        }
        for (auto [v, w] : g[u])
            if (v != to[u][0]) {
                to[v][0] = u;
                mn[v][0] = w;
                dep[v] = dep[u] + 1;
                q.push_back(v);
            }
    }
}

int ask(int a, int b) {
    if (find(a) != find(b)) return -1;
    int ans = INT_MAX;
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int p = 0; p < H; p++)
        if (d >> p & 1) {
            ans = min(ans, mn[a][p]);  // 先看这一段路，再跳过去。跳了以后，a 就变了
            a = to[a][p];
        }
    if (a == b) return ans;
    for (int p = H - 1; p >= 0; p--)
        if (to[a][p] != to[b][p]) {
            ans = min({ans, mn[a][p], mn[b][p]});
            a = to[a][p];
            b = to[b][p];
        }
    return min({ans, mn[a][0], mn[b][0]});  // 最后还差 1 步，这两条边也要看
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m;
    for (int i = 0; i < m; i++) cin >> e[i].u >> e[i].v >> e[i].w;
    // 最大生成树：限重从大到小看，两头还没有连起来，才留下这条路
    sort(e, e + m, [](const Edge& a, const Edge& b) { return a.w > b.w; });
    for (int i = 1; i <= n; i++) fa[i] = i;
    for (int i = 0; i < m; i++) {
        auto [u, v, w] = e[i];
        int x = find(u), y = find(v);
        if (x == y) continue;
        fa[x] = y;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    // 城市可能不是全都连着的，所以可能有好几棵树，每棵都要算
    for (int i = 1; i <= n; i++)
        if (!dep[i]) build(i);
    cin >> q;
    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << ask(x, y) << "\n";
    }
    return 0;
}
