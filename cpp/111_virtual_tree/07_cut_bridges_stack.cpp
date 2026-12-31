// 题目 3 的另一种写法：用一个栈来建虚树，一边建，一边就把答案算出来
// 对应原库：class180/Code03_War1.java、class180/Code03_War2.java（buildVirtualTree2）
// 测试链接：https://www.luogu.com.cn/problem/P2495
//
// 输入、输出和 03_cut_bridges.cpp 一样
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
int mn[N];  // mn[x]：从 1 走到 x，路上最便宜的那座桥
int t[N], k;
int stk[N], tp;  // 栈里，从下到上，是树上从上往下的一条链
bool key[N];
ll s[N];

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

// v 的下面不会再有新的点了，把它的结果交给父亲 u
void finish(int v, int u) {
    s[u] += key[v] ? mn[v] : min<ll>(mn[v], s[v]);
    s[v] = 0, key[v] = false;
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
        cin >> k;
        for (int i = 1; i <= k; i++) cin >> t[i], key[t[i]] = true;
        sort(t + 1, t + k + 1, before);
        stk[tp = 1] = 1;
        for (int i = 1; i <= k; i++) {
            int x = t[i], z = lca(x, stk[tp]);
            // 比 z 深的，都不是 x 的祖先，后面来的点也不会在它们下面，可以拿走了
            while (tp > 1 && dep[stk[tp - 1]] >= dep[z]) finish(stk[tp], stk[tp - 1]), tp--;
            if (stk[tp] != z) finish(stk[tp], z), stk[tp] = z;  // z 是新的点，夹在中间
            stk[++tp] = x;
        }
        while (tp > 1) finish(stk[tp], stk[tp - 1]), tp--;  // 剩下的，从下往上都交上去
        cout << s[1] << "\n";
        s[1] = 0;
    }
    return 0;
}
