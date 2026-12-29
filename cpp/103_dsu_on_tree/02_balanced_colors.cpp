// 一棵树有 n 个点，根是 1，每个点有一种颜色
// 一棵子树里，出现了的颜色，每种的个数都一样多，就叫颜色平衡树。有几棵子树是颜色平衡树？
// 对应原库：class163/Code02_ColorBanlance1.java、class163/Code02_ColorBanlance2.java、class163/Code02_ColorBanlance3.java
// 测试链接：https://www.luogu.com.cn/problem/P9233
//
// 输入：第一行 n（最大 20 万）；后面 n 行，每行两个数：颜色（1 到 20 万）、父亲是谁
//       1 号点的父亲写 0，别的点，父亲的编号比自己小
// 输出：一个数
// 样例输入：
// 6
// 2 0
// 2 1
// 1 2
// 3 3
// 3 4
// 1 4
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
int n, c[N], ans;
vector<int> g[N];
int fa[N], sz[N], son[N], dfn[N], at[N];
int cnt[N], kinds, mx;  // 桶：每种颜色有几个；一共有几种颜色；最多的那种有几个

void prepare() {
    for (int u = n; u >= 1; u--) {  // 父亲的编号比自己小，所以倒着走，孩子一定先算好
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

void add(int u) {
    int x = ++cnt[c[u]];
    if (x == 1) kinds++;
    mx = max(mx, x);
}

void solve(int t) {
    int u = t;
    while (son[u]) u = son[u];
    for (; u != fa[t]; u = fa[u]) {
        add(u);
        for (int i = dfn[u] + 1 + sz[son[u]]; i < dfn[u] + sz[u]; i++) add(at[i]);
        // 每种最多 mx 个。加起来正好是 kinds * mx 个，说明每种都是 mx 个
        // 要转成 long long：10 万种、最多的有 10 万个，乘起来就超过 int 了
        if ((long long)kinds * mx == sz[u]) ans++;
    }
    for (int i = dfn[t]; i < dfn[t] + sz[t]; i++) cnt[c[at[i]]] = 0;
    kinds = mx = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> c[i] >> fa[i];
        g[fa[i]].push_back(i);
    }
    prepare();
    for (int u = 1; u <= n; u++)
        if (u != son[fa[u]]) solve(u);
    cout << ans << "\n";
    return 0;
}
