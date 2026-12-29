// 和 01 是同一道题：x 的子树里，一共有几种颜色？这里是递归的写法，别人的代码大多是这样写的
// 对应原库：class163/Code01_DsuOnTree1.java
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
int sz[N], son[N], dfn[N], at[N], tot;
int cnt[N], kinds;

void dfs1(int u, int f) {
    dfn[u] = ++tot, at[tot] = u;
    sz[u] = 1;
    for (int v : g[u])
        if (v != f) {
            dfs1(v, u);
            sz[u] += sz[v];
            if (sz[v] > sz[son[u]]) son[u] = v;
        }
}

void add(int u) {
    if (++cnt[c[u]] == 1) kinds++;
}

// keep：做完 u 的子树以后，桶里的东西要不要留着
void dfs2(int u, int f, bool keep) {
    for (int v : g[u])
        if (v != f && v != son[u]) dfs2(v, u, false);  // 先做别的孩子，做完就清空，不影响后面的
    if (son[u]) dfs2(son[u], u, true);                 // 最后做重儿子，做完留着
    add(u);
    for (int v : g[u])
        if (v != f && v != son[u])
            for (int i = dfn[v]; i < dfn[v] + sz[v]; i++) add(at[i]);  // 别的孩子，再放一遍
    ans[u] = kinds;
    if (keep) return;
    for (int i = dfn[u]; i < dfn[u] + sz[u]; i++) cnt[c[at[i]]] = 0;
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
    dfs1(1, 0);
    dfs2(1, 0, false);
    cin >> m;
    while (m--) {
        int x;
        cin >> x;
        cout << ans[x] << "\n";
    }
    return 0;
}
