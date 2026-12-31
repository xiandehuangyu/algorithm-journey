// 一棵有 n 个点的树，边有长度，每个点上有几个兵，一开始都是 0。选一个点放补给站，
// 要花的钱是：每个兵离补给站多远，全部加起来。m 次操作，每次 x 上的兵多了 v 个（v 可以是负的），
// 改完以后，补给站放在最省的地方，要花多少？
// 对应原库：class185/Code04_Fantasy1.java、class185/Code04_Fantasy2.java
// 测试链接：https://www.luogu.com.cn/problem/P3345
//
// 输入：第一行 n m（最大都是 10 万）；后面 n - 1 行，每行 x y w（w 最大 1000），每个点最多连着 20 条边；
//       再 m 行，每行 x v（-1000 <= v <= 1000），兵的个数不会变成负的
// 输出：每次操作一行
// 样例输入：
// 10 5
// 1 2 1
// 2 3 1
// 2 4 1
// 1 5 1
// 2 6 1
// 2 7 1
// 5 8 1
// 7 9 1
// 1 10 1
// 3 1
// 2 1
// 8 1
// 3 1
// 4 1
// 样例输出：
// 0
// 1
// 4
// 5
// 6

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 100005, LOG = 18;

int n, m, root;
int siz[N], fa[N], q[N];
bool del[N];
vector<pair<int, int>> g[N];
int up[N], lev[N], dis[LOG][N];
vector<pair<int, int>> side[N];  // c 的每一边：挨着 c 的是谁，那一边的重心是谁
// c 这一块里，一共有几个兵；全都走到 c，要多少；全都走到 up[c]，要多少
ll num[N], all[N], part[N];

int walk(int s, int k) {
    int len = 0;
    q[len++] = s, fa[s] = 0, dis[k][s] = 0;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (auto [v, w] : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dis[k][v] = dis[k][u] + w;
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s, int k) {
    int len = walk(s, k);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

int build(int s, int p, int k) {  // 返回这一块的重心
    int c = centroid(s, k);
    up[c] = p, lev[c] = k;
    walk(c, k);
    del[c] = true;
    for (auto [v, w] : g[c])
        if (!del[v]) side[c].push_back({v, build(v, c, k + 1)});
    return c;
}

void change(int x, int v) {
    for (int c = x; c; c = up[c]) {
        num[c] += v;
        all[c] += (ll)v * dis[lev[c]][x];
        if (up[c]) part[c] += (ll)v * dis[lev[c] - 1][x];
    }
}

// 补给站放在 x，一共要多少
ll cost(int x) {
    ll res = 0;
    for (int c = x, son = 0; c; son = c, c = up[c]) {
        ll d = dis[lev[c]][x];
        res += all[c] + num[c] * d;                // 这一块里的兵，都先走到 c，再走到 x
        if (son) res -= part[son] + num[son] * d;  // 和 x 在同一边的，不用走到 c，减掉
    }
    return res;
}

ll best() {
    for (int c = root;;) {
        ll now = cost(c);
        int to = 0;
        for (auto [u, h] : side[c])  // 往旁边走一步，看看会不会更省。最多只有一边更省，最省的地方就在那一边
            if (cost(u) < now) {
                to = h;
                break;
            }
        if (!to) return now;  // 往哪边走都不会更省，就是这里了
        c = to;               // 不用一步一步地走，直接去那一边的重心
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
    root = build(1, 0, 1);
    while (m--) {
        int x, v;
        cin >> x >> v;
        change(x, v);
        cout << best() << "\n";
    }
    return 0;
}
