// 一个仙人掌，边有长短，没有重复的边。q 次问：从 x 到 y，最短的路有多长？
// 对应原库：class200/Code06_CactusShortestPaths1.java、class200/Code06_CactusShortestPaths2.java
// 测试链接：https://www.luogu.com.cn/problem/P5236
//
// 输入：第一行 n、m、q（n 和 q 最大 1 万，m 最大 2 万）；后面 m 行，每行 u v w，是一条长 w 的边（w 最大 10^5）
//       再 q 行，每行 x y
// 输出：q 行，每行一个数
// 样例输入：
// 9 10 2
// 1 2 1
// 1 4 1
// 3 4 1
// 2 3 1
// 3 7 1
// 7 8 2
// 7 9 2
// 1 5 3
// 1 6 4
// 5 6 1
// 1 9
// 5 7
// 样例输出：
// 5
// 6

#include <bits/stdc++.h>
using namespace std;

const int N = 10005;

int n, m, q;
vector<pair<int, int>> g[N];      // 邻居、边长
int fa[N], w[N], dfn[N], cur[N];  // w[x]：x 和 fa[x] 之间的边多长
vector<int> order;
int on[N], cnt;
int pos[N];  // 从环最上面的点出发，顺着一边走到 x，走了多远
int all[N];  // 一个环，一圈多长

void find_rings() {
    vector<int> path = {1};
    order = {1};
    dfn[1] = 1;
    while (!path.empty()) {
        int u = path.back();
        if (cur[u] == (int)g[u].size()) {
            path.pop_back();
            continue;
        }
        auto [v, l] = g[u][cur[u]++];
        if (!dfn[v]) {
            fa[v] = u, w[v] = l;
            order.push_back(v);
            dfn[v] = order.size();
            path.push_back(v);
        } else if (v != fa[u] && dfn[v] < dfn[u]) {
            int d = l;  // 从 v 出发，先走这条边到 u，再一路往上爬，绕回 v
            cnt++;
            for (int x = u; x != v; x = fa[x]) on[x] = cnt, pos[x] = d, d += w[x];
            all[cnt] = d;
        }
    }
}

// 圆方树：1～n 是原来的点，第 i 个环的方点，编号是 n + i
int up[N * 2];    // 在圆方树上，上面是谁
int dist[N * 2];  // 从 1 出发，最短多远。方点就写环最上面那个点的
int dep[N * 2], sz[N * 2], son[N * 2], top[N * 2];
vector<int> seq;  // 圆方树上的点，上面的排在前面

void build() {
    for (int x : order) {
        int p = fa[x];
        if (on[x]) {  // 环上的点，接在方点下面
            p = n + on[x];
            // x 是环上最先走到的，它的父亲就是环最上面的点，这时候把方点放进来
            if (!up[p]) up[p] = fa[x], dist[p] = dist[fa[x]], seq.push_back(p);
            dist[x] = dist[p] + min(pos[x], all[on[x]] - pos[x]);  // 走短的那一边
        } else {
            dist[x] = dist[p] + w[x];
        }
        up[x] = p;
        seq.push_back(x);
    }
    for (int i = (int)seq.size() - 1; i >= 0; i--) {  // 树链剖分，和第 102 章一样
        int x = seq[i], p = up[x];
        sz[x]++, sz[p] += sz[x];
        if (sz[x] > sz[son[p]]) son[p] = x;
    }
    for (int x : seq) {
        dep[x] = dep[up[x]] + 1;
        top[x] = up[x] && x == son[up[x]] ? top[up[x]] : x;
    }
}

int query(int x, int y) {
    int a = 0, b = 0, u = x, v = y;  // a、b：最后一次往上跳，是从谁跳上来的
    while (top[u] != top[v]) {
        if (dep[top[u]] > dep[top[v]]) a = top[u], u = up[a];
        else b = top[v], v = up[b];
    }
    if (dep[u] > dep[v]) a = son[v], u = v;  // 在同一条链上了，上面的是公共祖先，下面的从它的重儿子那边来
    else if (dep[u] < dep[v]) b = son[u];
    if (u <= n) return dist[x] + dist[y] - 2 * dist[u];
    // 公共祖先是方点：x 走到环上的 a，y 走到环上的 b，a 和 b 之间走短的那一边
    int d = abs(pos[a] - pos[b]);
    return dist[x] - dist[a] + dist[y] - dist[b] + min(d, all[u - n] - d);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> q;
    while (m--) {
        int u, v, l;
        cin >> u >> v >> l;
        g[u].push_back({v, l});
        g[v].push_back({u, l});
    }
    find_rings();
    build();
    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << query(x, y) << "\n";
    }
    return 0;
}
