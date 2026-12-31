// 一棵树有 n 个城市。问 q 次，每次给出 k 个重要的城市：
// 占领一个不重要的城市，它就走不通了。最少占领几个，才能让重要的城市两两走不通？做不到就打印 -1
// 对应原库：class180/Code01_KingdomAndCities1.java、class180/Code01_KingdomAndCities2.java
// 测试链接：https://www.luogu.com.cn/problem/CF613D
//
// 输入：第一行 n（最大 10 万）；后面 n - 1 行，每行两个城市，之间有一条路；然后一行 q（最大 10 万）；
//       再 q 行，每行先是 k，然后是 k 个不一样的城市。所有的 k 加起来，不超过 10 万
// 输出：q 行
// 样例输入：
// 4
// 1 3
// 2 3
// 4 3
// 4
// 2 1 2
// 3 2 3 4
// 3 1 2 4
// 4 1 2 3 4
// 样例输出：
// 1
// -1
// 1
// -1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n;
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N];
int t[N * 2], len;  // 虚树里的点，按 dfn 从小到大。k 个关键点，最多再添 k - 1 个，所以开两倍
int up[N];          // up[x]：在虚树里，x 的父亲是谁
bool key[N];        // 是不是重要的城市
int cnt[N];         // cnt[u]：有几个孩子那边，还有重要的城市能走到 u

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
        cin >> len;
        for (int i = 1; i <= len; i++) cin >> t[i], key[t[i]] = true;
        int ans = 0;
        for (int i = 1; i <= len; i++)
            if (key[fa[t[i]]]) ans = -1;  // 挨着的两个都重要，中间没有城市可以占领
        if (ans == 0) {
            build();
            for (int i = len; i >= 1; i--) {  // 从后往前，就是从下往上：孩子的 dfn 总比父亲大
                int u = t[i];
                if (key[u]) ans += cnt[u], cnt[u] = 1;   // u 自己不能占领，每个孩子那边都要占领一个
                else if (cnt[u] > 1) ans++, cnt[u] = 0;  // 占领 u，几个孩子那边就全都断开了
                if (i > 1) cnt[up[u]] += cnt[u];
                cnt[u] = 0;
            }
        }
        for (int i = 1; i <= len; i++) key[t[i]] = false;  // 只清空用过的点。整个数组都清空，就太慢了
        cout << ans << "\n";
    }
    return 0;
}
