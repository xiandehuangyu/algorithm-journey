// 一棵树有 n 个点，根是 1，每条边上有一个字母（a 到 v，一共 22 种）
// 一条路上的字母，换换先后能排成回文串，就是好路。每个点的子树里，最长的好路有几条边？
// 对应原库：class163/Code06_RearrangePalindrome1.java、class163/Code06_RearrangePalindrome2.java
// 测试链接：https://www.luogu.com.cn/problem/CF741D
// 测试链接：https://codeforces.com/problemset/problem/741/D
//
// 输入：第一行 n（最大 50 万）；后面 n - 1 行，第 i 行是点 i + 1 的父亲（编号比自己小）和这条边上的字母
// 输出：一行 n 个数，第 i 个是点 i 的答案
// 样例输入：
// 4
// 1 s
// 2 a
// 3 s
// 样例输出：
// 3 1 1 0

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, INF = 1e9;
int n, ans[N];
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], dfn[N], at[N];
int s[N];           // s[u]：从根到 u，每个字母出现了奇数次还是偶数次。第 j 位是 1，就是奇数次
int best[1 << 22];  // 桶：best[x] 是 s 等于 x 的点里面，最深的在第几层

void prepare() {
    for (int u = n; u >= 1; u--) {
        int f = fa[u];
        sz[u]++;
        if (f == 0) continue;
        sz[f] += sz[u];
        if (sz[u] > sz[son[f]]) son[f] = u;
    }
    dfn[1] = 1;
    for (int u = 1; u <= n; u++) {
        at[dfn[u]] = u;
        int next = dfn[u] + 1;
        if (son[u]) dfn[son[u]] = next, next += sz[son[u]];
        for (int v : g[u])
            if (v != son[u]) dfn[v] = next, next += sz[v];
    }
}

// 一头是 v，另一头在桶里，两头的最近公共祖先是 u，最长有几条边
void query(int v, int u) {
    int d = best[s[v]];                                              // 每个字母都是偶数次
    for (int j = 0; j < 22; j++) d = max(d, best[s[v] ^ (1 << j)]);  // 只有第 j 个是奇数次
    ans[u] = max(ans[u], d + dep[v] - 2 * dep[u]);
}

void add(int v) {
    best[s[v]] = max(best[s[v]], dep[v]);
}

void solve(int t) {
    int u = t;
    while (son[u]) u = son[u];
    for (; u != fa[t]; u = fa[u]) {
        query(u, u), add(u);
        for (int l = dfn[u] + 1 + sz[son[u]]; l < dfn[u] + sz[u];) {
            int r = l + sz[at[l]];  // 排在第 l 个的是一个孩子，它的子树是第 l 到 r - 1 个
            // 整棵子树都问完，再整棵放进去。不然两头会在同一个孩子里，那条路没有经过 u
            for (int i = l; i < r; i++) query(at[i], u);
            for (int i = l; i < r; i++) add(at[i]);
            l = r;
        }
    }
    for (int i = dfn[t]; i < dfn[t] + sz[t]; i++) best[s[at[i]]] = -INF;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 2; i <= n; i++) {
        char x;
        cin >> fa[i] >> x;
        g[fa[i]].push_back(i);
        dep[i] = dep[fa[i]] + 1;
        s[i] = s[fa[i]] ^ (1 << (x - 'a'));
    }
    prepare();
    fill(best, best + (1 << 22), -INF);  // 没有的格子，放一个很小的数，就不用再判断有没有
    for (int u = 1; u <= n; u++)
        if (u != son[fa[u]]) solve(u);
    // 上面只算了经过 u 的路。不经过 u 的，整条都在某个孩子的子树里
    for (int i = n; i > 1; i--) ans[fa[i]] = max(ans[fa[i]], ans[i]);
    for (int i = 1; i <= n; i++) cout << ans[i] << " ";
    cout << "\n";
    return 0;
}
