// 一棵树有 n 个点，根是 1，每个点有一种颜色。一棵子树里，个数最多的颜色，可能有好几种，把它们的编号加起来
// 每个点的子树都要回答
// 对应原库：class163/Code03_LomsatGelral1.java、class163/Code03_LomsatGelral2.java
// 测试链接：https://www.luogu.com.cn/problem/CF600E
// 测试链接：https://codeforces.com/problemset/problem/600/E
//
// 输入：第一行 n（最大 10 万）；第二行 n 个数，是每个点的颜色，在 1 到 n 之间；后面 n - 1 行，每行两个点，之间有一条边
// 输出：一行 n 个数，第 i 个是点 i 的答案
// 样例输入：
// 4
// 1 2 3 4
// 1 2
// 2 3
// 2 4
// 样例输出：
// 10 9 3 4

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, c[N];
long long ans[N];
vector<int> g[N];
int fa[N], sz[N], son[N], dfn[N], at[N];
int cnt[N], mx;  // 桶：每种颜色有几个；最多的那种有几个
long long sum;   // 正好有 mx 个的颜色，编号加起来。最大大约 50 亿，超过 int

void prepare() {
    vector<int> order = {1};
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : g[u])
            if (v != fa[u]) fa[v] = u, order.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], f = fa[u];
        sz[u]++;
        if (f == 0) continue;
        sz[f] += sz[u];
        if (sz[u] > sz[son[f]]) son[f] = u;
    }
    dfn[1] = 1;
    for (int u : order) {
        at[dfn[u]] = u;
        int next = dfn[u] + 1;
        if (son[u]) dfn[son[u]] = next, next += sz[son[u]];
        for (int v : g[u])
            if (v != fa[u] && v != son[u]) dfn[v] = next, next += sz[v];
    }
}

void add(int u) {
    int x = ++cnt[c[u]];
    if (x > mx) mx = x, sum = c[u];  // 比以前的都多，以前的都不算了
    else if (x == mx) sum += c[u];   // 一样多，也算一个
}

void solve(int t) {
    int u = t;
    while (son[u]) u = son[u];
    for (; u != fa[t]; u = fa[u]) {
        add(u);
        for (int i = dfn[u] + 1 + sz[son[u]]; i < dfn[u] + sz[u]; i++) add(at[i]);
        ans[u] = sum;
    }
    for (int i = dfn[t]; i < dfn[t] + sz[t]; i++) cnt[c[at[i]]] = 0;
    mx = sum = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> c[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    prepare();
    for (int u = 1; u <= n; u++)
        if (u != son[fa[u]]) solve(u);
    for (int i = 1; i <= n; i++) cout << ans[i] << " ";
    cout << "\n";
    return 0;
}
