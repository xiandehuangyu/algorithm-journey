// 一棵树有 n 个点，根是 1，每个点有一种颜色。问 m 次：x 的子树里，一共有几种颜色？
// 对应原库：class163/Code01_DsuOnTree2.java、class163/Code01_DsuOnTree3.java
// 测试链接：https://www.luogu.com.cn/problem/U41492
//
// 输入：第一行 n（最大 10 万）；后面 n - 1 行，每行两个点，之间有一条边；
//       再一行 n 个数，是每个点的颜色，在 0 到 n 之间；再一行 m（最大 10 万）；后面 m 行，每行一个 x
// 输出：每次问，打印一行
// 样例输入：
// 5
// 1 2
// 1 3
// 2 4
// 2 5
// 1 2 2 3 3
// 5
// 1
// 2
// 3
// 4
// 5
// 样例输出：
// 3
// 2
// 1
// 1
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, m, c[N], ans[N];
vector<int> g[N];
int fa[N], sz[N], son[N];  // 父亲、子树有几个点、重儿子（子树最大的孩子，没有孩子就是 0）
int dfn[N], at[N];         // dfn[u]：u 排第几个；at[i]：排第 i 个的是谁
int cnt[N], kinds;         // 桶：每种颜色有几个；一共有几种颜色

void prepare() {  // 和第 102 章一样，只是少几样
    vector<int> order = {1};
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : g[u])
            if (v != fa[u]) fa[v] = u, order.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], f = fa[u];
        sz[u]++;
        if (f == 0) continue;  // 根没有父亲。这样 sz[0] 一直是 0，后面会用到
        sz[f] += sz[u];
        if (sz[u] > sz[son[f]]) son[f] = u;
    }
    dfn[1] = 1;
    for (int u : order) {
        at[dfn[u]] = u;
        int next = dfn[u] + 1;
        if (son[u]) dfn[son[u]] = next, next += sz[son[u]];  // 重儿子的整棵子树，紧跟在 u 后面
        for (int v : g[u])
            if (v != fa[u] && v != son[u]) dfn[v] = next, next += sz[v];
    }
}

void add(int u) {
    if (++cnt[c[u]] == 1) kinds++;
}

void solve(int t) {  // 做一条链，t 是最上面的点
    int u = t;
    while (son[u]) u = son[u];  // 从最下面开始，往上走
    for (; u != fa[t]; u = fa[u]) {
        add(u);
        // 重儿子的子树，已经在桶里了。别的孩子的子树，排在它的后面，正好是连续的一段
        for (int i = dfn[u] + 1 + sz[son[u]]; i < dfn[u] + sz[u]; i++) add(at[i]);
        ans[u] = kinds;
    }
    // 清空，留给下一条链用。只清用过的格子，不能把整个桶都清一遍
    for (int i = dfn[t]; i < dfn[t] + sz[t]; i++) cnt[c[at[i]]] = 0;
    kinds = 0;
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
    for (int i = 1; i <= n; i++) cin >> c[i];
    prepare();
    for (int u = 1; u <= n; u++)
        if (u != son[fa[u]]) solve(u);  // 不是父亲的重儿子，就是一条链最上面的点
    cin >> m;
    while (m--) {
        int x;
        cin >> x;
        cout << ans[x] << "\n";
    }
    return 0;
}
