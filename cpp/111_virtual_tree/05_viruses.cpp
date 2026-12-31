// 一棵树有 n 个城市。问 q 次，每次有 k 种病毒，第 j 种从城市 v 开始，一轮能走 s 步。
// 每一轮，先是 1 号病毒传，再是 2 号，一直到 k 号；已经有病毒的城市，别的病毒进不去，也过不去。
// 一直传到每个城市都有病毒。给出 m 个城市，各是几号病毒？
// 对应原库：class180/Code05_TreelandAndViruses1.java、class180/Code05_TreelandAndViruses2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1320E
//
// 输入：第一行 n（最大 20 万）；后面 n - 1 行，每行两个城市，之间有一条路；然后一行 q（最大 20 万）；
//       再 q 组：第一行 k、m；后面 k 行，每行 v、s（最大 100 万），开始的城市都不一样；再一行 m 个不一样的城市。
//       所有的 k 加起来、所有的 m 加起来，都不超过 20 万
// 输出：q 行，每行 m 个数，按读进来的先后
// 样例输入：
// 7
// 1 2
// 1 3
// 2 4
// 2 5
// 3 6
// 3 7
// 3
// 2 2
// 4 1
// 7 1
// 1 3
// 2 2
// 4 3
// 7 1
// 1 3
// 3 3
// 1 1
// 4 100
// 7 100
// 1 2 3
// 样例输出：
// 1 2
// 1 1
// 1 1 1

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
int n;
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N];
int t[N * 4], len;   // 虚树里的点，按 dfn 从小到大。病毒和要问的城市，加起来最多 2n 个，所以开四倍
int up[N];           // up[x]：在虚树里，x 的父亲是谁
int st[N], s[N];     // 第 j 种病毒从哪里开始，一轮走几步
int own[N], dis[N];  // x 现在是几号病毒，它从开始的地方走过来，走了几步
int ask[N];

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

// j 号病毒要走 d 步，走到的时候，是第几轮。除不尽，就要多一轮
int when(int j, int d) { return (d + s[j] - 1) / s[j]; }

// j 号病毒走 d 步能到 x。比现在的早，或者同一轮、编号小，就换成它
void take(int x, int j, int d) {
    if (own[x]) {
        int a = when(j, d), b = when(own[x], dis[x]);
        if (a > b || (a == b && j >= own[x])) return;
    }
    own[x] = j, dis[x] = d;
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
        int k, m;
        cin >> k >> m;
        len = 0;
        for (int i = 1; i <= k; i++) cin >> st[i] >> s[i], t[++len] = st[i];
        for (int i = 1; i <= m; i++) cin >> ask[i], t[++len] = ask[i];
        build();
        for (int i = 1; i <= len; i++) own[t[i]] = 0;
        for (int i = 1; i <= k; i++) take(st[i], i, 0);
        for (int i = len; i >= 2; i--) {  // 从下往上：下面最早来的是谁，告诉父亲
            int v = t[i], u = up[v];
            if (own[v]) take(u, own[v], dis[v] + dep[v] - dep[u]);  // 下面可能一种病毒都没有
        }
        for (int i = 2; i <= len; i++) {  // 从上往下：父亲的已经定好了，告诉孩子
            int v = t[i], u = up[v];
            take(v, own[u], dis[u] + dep[v] - dep[u]);
        }
        for (int i = 1; i <= m; i++) cout << own[ask[i]] << " \n"[i == m];
    }
    return 0;
}
