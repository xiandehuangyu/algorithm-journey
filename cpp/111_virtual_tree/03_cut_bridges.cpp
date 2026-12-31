// 一棵树有 n 个岛，每座桥有一个价钱。问 q 次，每次给出 k 个岛（不会有 1 号岛）：
// 炸掉几座桥，让 1 号岛走不到这 k 个岛里的任何一个，最少花多少？
// 对应原库：class180/Code03_War1.java、class180/Code03_War2.java
// 测试链接：https://www.luogu.com.cn/problem/P2495
//
// 输入：第一行 n（最大 25 万）；后面 n - 1 行，每行 u、v、w：u 和 v 之间有一座桥，炸掉它要花 w（最大 10 万）；
//       然后一行 q（最大 50 万）；再 q 行，每行先是 k，然后是 k 个不一样的岛。所有的 k 加起来，不超过 50 万
// 输出：q 行
// 样例输入：
// 10
// 1 5 13
// 1 9 6
// 2 1 19
// 2 4 8
// 2 3 91
// 5 6 8
// 7 5 4
// 7 8 31
// 10 7 9
// 3
// 2 10 6
// 4 5 7 8 3
// 3 9 4 6
// 样例输出：
// 12
// 32
// 22

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 250005;
int n;
vector<pair<int, int>> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N];
int mn[N];          // mn[x]：从 1 走到 x，路上最便宜的那座桥
int t[N * 2], len;  // 虚树里的点，按 dfn 从小到大
int up[N];          // up[x]：在虚树里，x 的父亲是谁
bool key[N];
ll s[N];  // s[u]：u 的每个孩子那边，各自最少花多少，加起来

// 父亲、深度、子树大小、重链、dfn，和第 102 章一样
void prepare() {
    vector<int> order = {1};  // 一层一层地走。不用递归：树可能是一条很长的链
    dep[1] = 1, mn[1] = 1e9;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (auto [v, w] : g[u])
            if (v != fa[u]) {
                fa[v] = u, dep[v] = dep[u] + 1, mn[v] = min(mn[u], w);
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    prepare();
    int q;
    cin >> q;
    while (q--) {
        cin >> len;
        for (int i = 1; i <= len; i++) cin >> t[i], key[t[i]] = true;
        t[++len] = 1;  // 问的是从 1 出发，所以 1 也要放进来
        build();
        for (int i = len; i >= 2; i--) {
            int v = t[i];
            // v 自己就不能走到，只能在它上面断开；不然还可以让它的孩子各自断开，看哪个便宜
            s[up[v]] += key[v] ? mn[v] : min<ll>(mn[v], s[v]);
            s[v] = 0, key[v] = false;
        }
        cout << s[1] << "\n";
        s[1] = 0;
    }
    return 0;
}
