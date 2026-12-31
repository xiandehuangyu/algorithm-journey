// 一棵树有 n 个村庄，每条路有长度。一开始，哪里都没有宝物。m 次变动，每次给出一个村庄：
// 没有宝物的，变成有；有的，变成没有。每次变动以后，问：随便从哪个村庄开始，把宝物都找到，再走回来，最少走多远？
// 对应原库：class180/Code06_TreasureHunt1.java、class180/Code06_TreasureHunt2.java
// 测试链接：https://www.luogu.com.cn/problem/P3320
//
// 输入：第一行 n、m（最大都是 10 万）；后面 n - 1 行，每行 x、y、z：x 和 y 之间有一条路，长度是 z（最大 10^9）；
//       再 m 行，每行一个村庄
// 输出：m 行
// 样例输入：
// 4 5
// 1 2 30
// 2 3 50
// 2 4 60
// 2
// 3
// 4
// 2
// 1
// 样例输出：
// 0
// 100
// 220
// 220
// 280

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;
int n, m;
vector<pair<int, int>> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N], at[N];  // at[i]：dfn 是 i 的点
ll dis[N];                                                // dis[x]：从 1 走到 x，有多远

// 父亲、深度、子树大小、重链、dfn，和第 102 章一样
void prepare() {
    vector<int> order = {1};  // 一层一层地走。不用递归：树可能是一条很长的链
    dep[1] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (auto [v, w] : g[u])
            if (v != fa[u]) {
                fa[v] = u, dep[v] = dep[u] + 1, dis[v] = dis[u] + w;
                order.push_back(v);
            }
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], f = fa[u];
        sz[u]++, sz[f] += sz[u];
        if (sz[u] > sz[son[f]]) son[f] = u;
    }
    top[1] = dfn[1] = 1;
    for (int u : order) {
        at[dfn[u]] = u;
        int next = dfn[u] + 1;
        if (son[u]) top[son[u]] = top[u], dfn[son[u]] = next, next += sz[son[u]];
        for (auto [v, w] : g[u])
            if (v != fa[u] && v != son[u]) top[v] = v, dfn[v] = next, next += sz[v];
    }
}

int lca(int a, int b) {
    while (top[a] != top[b]) {
        if (dep[top[a]] < dep[top[b]]) swap(a, b);
        a = fa[top[a]];
    }
    return dep[a] < dep[b] ? a : b;
}

ll dist(int a, int b) { return dis[a] + dis[b] - 2 * dis[lca(a, b)]; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    prepare();
    set<int> s;  // 有宝物的村庄，放的是 dfn，从小到大
    ll ans = 0;
    while (m--) {
        int x;
        cin >> x;
        // 本来就有，就放不进去。不管是加还是拿，先都让 x 在里面，找它的左右邻居
        bool add = s.insert(dfn[x]).second;
        auto it = s.find(dfn[x]);
        // 围成一圈：最前面的，左边是最后面的；最后面的，右边是最前面的
        int l = at[it == s.begin() ? *s.rbegin() : *prev(it)];
        int r = at[next(it) == s.end() ? *s.begin() : *next(it)];
        ll d = dist(l, x) + dist(x, r) - dist(l, r);  // 有 x 和没有 x，差这么多
        if (add) ans += d;
        else ans -= d, s.erase(it);
        cout << ans << "\n";
    }
    return 0;
}
