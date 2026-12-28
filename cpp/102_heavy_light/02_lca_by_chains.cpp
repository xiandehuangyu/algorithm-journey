// 一棵有根的树，有 n 个点。问 m 次：a 和 b 的最近公共祖先是谁。不用倍增，用重链剖分
// 对应原库：class161/Code02_LCA1.java、class161/Code02_LCA2.java
// 测试链接：https://www.luogu.com.cn/problem/P3379
//
// 输入：第一行 n、m（最大都是 50 万）、根是谁；后面 n - 1 行，每行两个点，之间有一条边；再 m 行，每行 a、b
// 输出：每次问，打印一行
// 样例输入：
// 5 5 4
// 3 1
// 2 4
// 5 1
// 1 4
// 2 4
// 3 2
// 3 5
// 1 2
// 4 5
// 样例输出：
// 4
// 4
// 1
// 4
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;
int n, m, root;
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], top[N];

void prepare() {
    vector<int> order = {root};
    dep[root] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : g[u])
            if (v != fa[u]) fa[v] = u, dep[v] = dep[u] + 1, order.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], f = fa[u];
        sz[u]++;
        sz[f] += sz[u];
        if (sz[u] > sz[son[f]]) son[f] = u;
    }
    // 只要知道链头是谁。没有线段树，所以不用排 dfn
    // 从上往下走，父亲的链头一定先算好：重儿子和父亲同一条链，别的孩子自己当链头
    for (int u : order) top[u] = u != root && u == son[fa[u]] ? top[fa[u]] : u;
}

int lca(int a, int b) {
    while (top[a] != top[b]) {
        if (dep[top[a]] < dep[top[b]]) swap(a, b);
        a = fa[top[a]];
    }
    return dep[a] < dep[b] ? a : b;  // 在同一条链上了，浅的那个就是答案
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> root;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    prepare();
    while (m--) {
        int a, b;
        cin >> a >> b;
        cout << lca(a, b) << "\n";
    }
    return 0;
}
