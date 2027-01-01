// 一棵有根的树，有 n 个点。问 m 次：a 和 b 的最近公共祖先是谁？
// 写法 1：把树走一圈，排成一排（欧拉序），再用 ST 表。每次问，只看表里的两格
// 对应原库：class186/Code01_EulerLCA1.java、class186/Code01_EulerLCA2.java
// 测试链接：https://www.luogu.com.cn/problem/P3379
//
// 输入：第一行 n、m（最大都是 50 万）、根是谁；后面 n - 1 行，每行两个点，之间有一条边；再 m 行，每行 a、b
// 输出：每次问，打印一行
// 样例输入：
// 9 4 1
// 1 2
// 1 3
// 2 4
// 2 5
// 3 6
// 4 7
// 4 8
// 7 9
// 9 6
// 5 9
// 4 8
// 7 7
// 样例输出：
// 1
// 2
// 4
// 7

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, H = 20;  // 一圈最多 999999 格，不到 2 的 20 次方，所以 p 是 0 到 19
int n, m, root;
vector<int> g[N];
int fa[N], nxt[N];  // nxt[u]：下一次要去 u 的第几个邻居
int dfn[N], at[N];  // dfn[u]：u 是第几个走到的，当成它的新号码。at 反过来：号码是 i 的，是谁
int pos[N];         // u 第一次出现在第几格
int mn[H][N * 2];   // mn[p][i]：从第 i 格开始，一共 2 的 p 次方格里，最小的号码

void build() {
    int cnt = 0, len = 0;
    for (int u = root; u;) {  // 走一圈，每走一步就写一格。不用递归：可能是一条很长的链
        if (!dfn[u]) dfn[u] = ++cnt, at[cnt] = u, pos[u] = len + 1;
        mn[0][++len] = dfn[u];  // 写的是号码，不是 u：上面的点先走到，号码小，后面只要取最小
        int& i = nxt[u];
        if (i < (int)g[u].size() && g[u][i] == fa[u]) i++;  // 上面的，最后才回去
        if (i < (int)g[u].size()) {
            int v = g[u][i++];
            fa[v] = u, u = v;
        } else {
            u = fa[u];  // 下面都去过了，回到上面。根的上面是 0，就走完了
        }
    }
    for (int p = 1; (1 << p) <= len; p++)
        for (int i = 1; i + (1 << p) - 1 <= len; i++)
            mn[p][i] = min(mn[p - 1][i], mn[p - 1][i + (1 << (p - 1))]);
}

int lca(int a, int b) {
    int l = pos[a], r = pos[b];
    if (l > r) swap(l, r);
    int p = __lg(r - l + 1);
    return at[min(mn[p][l], mn[p][r - (1 << p) + 1])];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> root;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    build();
    while (m--) {
        int a, b;
        cin >> a >> b;
        cout << lca(a, b) << "\n";
    }
    return 0;
}
