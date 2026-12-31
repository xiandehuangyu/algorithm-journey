// 一棵树有 n 个点，挨着的两个点，距离是 1。问 q 次，每次给出 k 个点，每两个点之间，都要修一条通道，
// 通道的长度，就是两个点的距离。所有的通道加起来有多长？最短的多长？最长的多长？
// 对应原库：class180/Code02_BigProject1.java、class180/Code02_BigProject2.java
// 测试链接：https://www.luogu.com.cn/problem/P4103
//
// 输入：第一行 n（最大 100 万）；后面 n - 1 行，每行两个点，之间有一条边；然后一行 q（最大 5 万）；
//       再 q 组，每组两行：第一行 k，第二行 k 个不一样的点。所有的 k 加起来，不超过 2n
// 输出：q 行，每行三个数：一共多长，最短的，最长的
// 样例输入：
// 10
// 2 1
// 3 2
// 4 1
// 5 2
// 6 4
// 7 5
// 8 6
// 9 7
// 10 9
// 5
// 2
// 5 4
// 2
// 10 4
// 2
// 5 2
// 2
// 6 1
// 2
// 6 1
// 样例输出：
// 3 3 3
// 6 6 6
// 1 1 1
// 2 2 2
// 2 2 2

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 1000005, INF = 1e9;
int n;
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N];
int t[N * 2], len;  // 虚树里的点，按 dfn 从小到大
int up[N];          // up[x]：在虚树里，x 的父亲是谁
int num[N];         // num[x]：x 的下面，有几个选中的点，x 自己也算
int lo[N], hi[N];   // 从 x 往下，最近的、最远的选中的点，离 x 多远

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
        int k;
        cin >> k;
        len = k;
        for (int i = 1; i <= k; i++) cin >> t[i], num[t[i]] = 1;
        build();
        for (int i = 1; i <= len; i++) {  // 自己选中了，离自己 0 步。没有选中，就是还没找到
            int x = t[i];
            lo[x] = num[x] ? 0 : INF, hi[x] = num[x] ? 0 : -INF;
        }
        ll sum = 0;
        int mn = INF, mx = 0;
        for (int i = len; i >= 2; i--) {  // 从下往上。轮到 v 的时候，它的孩子都已经合进来了
            int v = t[i], u = up[v], d = dep[v] - dep[u];
            sum += (ll)num[v] * (k - num[v]) * d;  // 下面选一个，外面选一个，都要走过这一段
            mn = min(mn, lo[u] + d + lo[v]);       // u 里存的，是前面几个孩子的，和 v 拼起来
            mx = max(mx, hi[u] + d + hi[v]);
            num[u] += num[v];
            lo[u] = min(lo[u], lo[v] + d);
            hi[u] = max(hi[u], hi[v] + d);
        }
        for (int i = 1; i <= len; i++) num[t[i]] = 0;
        if (k == 1) mn = 0;  // 只有一个点，一条通道都没有
        cout << sum << " " << mn << " " << mx << "\n";
    }
    return 0;
}
