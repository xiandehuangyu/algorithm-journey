// 一棵树有 n 个点，挨着的两个点，距离是 1。问 q 次，每次给出 k 个议事处，
// 每个点都归最近的议事处管，一样近的，归编号小的。每个议事处管几个点？
// 对应原库：class180/Code04_WorldTree1.java、class180/Code04_WorldTree2.java
// 测试链接：https://www.luogu.com.cn/problem/P3233
//
// 输入：第一行 n（最大 30 万）；后面 n - 1 行，每行两个点，之间有一条边；然后一行 q（最大 30 万）；
//       再 q 组，每组两行：第一行 k，第二行 k 个不一样的点。所有的 k 加起来，不超过 30 万
// 输出：q 行，每行 k 个数，按读进来的先后
// 样例输入：
// 10
// 2 1
// 3 2
// 4 3
// 5 4
// 6 1
// 7 3
// 8 3
// 9 4
// 10 1
// 5
// 2
// 6 1
// 5
// 2 7 3 6 9
// 1
// 8
// 4
// 8 7 10 3
// 5
// 2 9 3 5 8
// 样例输出：
// 1 9
// 3 1 4 1 1
// 10
// 1 1 3 5
// 4 1 3 1 1

#include <bits/stdc++.h>
using namespace std;

const int N = 300005;
int n;
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N], at[N];  // at[i]：dfn 是 i 的点
int t[N * 2], len;                                        // 虚树里的点，按 dfn 从小到大
int up[N];                                                // up[x]：在虚树里，x 的父亲是谁
int h[N];                                                 // 读进来的议事处
int own[N], dis[N];                                       // x 归谁管，离它多远
int ans[N];

// 父亲、深度、子树大小、重链、dfn，和第 102 章一样
void prepare() {
    vector<int> order = {1};  // 一层一层地走。不用递归：树可能是一条很长的链
    dep[1] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : g[u])
            if (v != fa[u]) fa[v] = u, dep[v] = dep[u] + 1, order.push_back(v);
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
        for (int v : g[u])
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

// 从 x 往上走 k 步，是谁。也是沿着链跳
int jump(int x, int k) {
    while (dep[x] - dep[top[x]] < k) {
        k -= dep[x] - dep[top[x]] + 1;
        x = fa[top[x]];
    }
    return at[dfn[x] - k];  // 在这条链上了，往上几步，dfn 就小几
}

bool before(int a, int b) { return dfn[a] < dfn[b]; }

// 关键点已经放在 t[1..len] 里，把它们变成虚树
void build() {
    sort(t + 1, t + len + 1, before);
    int k = len;
    for (int i = 1; i < k; i++) t[++len] = lca(t[i], t[i + 1]);  // 挨着的两个，最近公共祖先也要
    sort(t + 1, t + len + 1, before);
    len = unique(t + 1, t + len + 1) - t - 1;                       // 可能有重复的，只留一个
    for (int i = 2; i <= len; i++) up[t[i]] = lca(t[i - 1], t[i]);  // 父亲，就看它和前一个
}

// 来了一个议事处 y，离 x 有 d 步。比现在的近，或者一样近、编号小，就换成它
void take(int x, int y, int d) {
    if (own[x] == 0 || d < dis[x] || (d == dis[x] && y < own[x])) own[x] = y, dis[x] = d;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    prepare();
    int q;
    cin >> q;
    while (q--) {
        int k;
        cin >> k;
        for (int i = 1; i <= k; i++) cin >> h[i], t[i] = h[i];
        len = k;
        t[++len] = 1;  // 1 也放进来，树上的每一个点，才都在它的下面，不会漏
        build();
        for (int i = 1; i <= len; i++) own[t[i]] = ans[t[i]] = 0;
        for (int i = 1; i <= k; i++) take(h[i], h[i], 0);
        for (int i = len; i >= 2; i--) {  // 从下往上：下面最近的是谁，告诉父亲
            int v = t[i], u = up[v];
            take(u, own[v], dis[v] + dep[v] - dep[u]);
        }
        for (int i = 2; i <= len; i++) {  // 从上往下：父亲的已经定好了，告诉孩子
            int v = t[i], u = up[v];
            take(v, own[u], dis[u] + dep[v] - dep[u]);
        }
        ans[own[1]] = n;  // 先当成所有的点，都归 1 的那一个管
        for (int i = 2; i <= len; i++) {
            int v = t[i], u = up[v], a = own[u], b = own[v], d = dep[v] - dep[u];
            if (a == b) continue;
            // 从 v 往上走 x 步：离 b 有 dis[v] + x 步，离 a 有 dis[u] + d - x 步。走到哪里为止，还归 b
            int w = dis[u] + d - dis[v];
            int c = jump(v, b < a ? w / 2 : (w - 1) / 2);  // 一样远的时候，b 的编号小，才归 b
            ans[b] += sz[c], ans[a] -= sz[c];              // c 的整棵子树，从 a 换到 b
        }
        for (int i = 1; i <= k; i++) cout << ans[h[i]] << " \n"[i == k];
    }
    return 0;
}
