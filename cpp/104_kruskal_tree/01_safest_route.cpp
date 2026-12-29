// 一张图有 n 个点、m 条边，每条边有一个危险程度。
// 问 q 次：从 x 走到 y，路上最危险的那条边，最少有多危险？走不到就打印 impossible
// 对应原库：class164/Code01_KruskalRebuild1.java、class164/Code01_KruskalRebuild2.java
// 测试链接：https://www.luogu.com.cn/problem/P2245
//
// 输入：第一行 n（最大 10 万）、m（最大 30 万）；下面 m 行，每行 x、y、w，一条边的两头和危险程度（最大 10^9）；
//       然后一行 q（最大 10 万）；下面 q 行，每行 x、y
// 输出：q 行
// 样例输入：
// 4 5
// 1 2 5
// 1 3 2
// 2 3 11
// 2 4 6
// 3 4 4
// 3
// 2 3
// 1 4
// 1 2
// 样例输出：
// 5
// 4
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, M = 300005, H = 17;  // 每合并一次，就多一个新点，最多多 n - 1 个，所以 N 要开两倍
struct Edge {
    int u, v, w;
} e[M];
int n, m, cnt;         // cnt：编号用到了几。1 到 n 是原来的点，后面的都是新点
int f[N];              // 并查集
int w[N];              // 新点上写的数：那一次合并，用的边有多危险
int to[N][H], dep[N];  // to[x][p]：在新的树上，从 x 往上跳 2 的 p 次方步，到哪里

int find(int x) {
    while (f[x] != x) x = f[x] = f[f[x]];  // 不用递归：新点一个套一个，最多有 n 层，递归太深可能会崩溃
    return x;
}

// 把合并的过程，画成一棵树
void build() {
    sort(e + 1, e + m + 1, [](const Edge& a, const Edge& b) { return a.w < b.w; });
    cnt = n;
    for (int i = 1; i <= n; i++) f[i] = i;
    for (int i = 1; i <= m; i++) {
        int a = find(e[i].u), b = find(e[i].v);
        if (a == b) continue;  // 早就连上了，这条边没有用
        cnt++;                 // 新建一个点，两堆的头都挂到它的下面，它就是合起来以后的头
        f[a] = f[b] = f[cnt] = cnt;
        to[a][0] = to[b][0] = cnt;
        w[cnt] = e[i].w;
    }
    // 父亲总是后来才建的，编号比孩子大。所以从大到小，就是从上往下，不用递归
    for (int x = cnt; x >= 1; x--) {
        dep[x] = dep[to[x][0]] + 1;
        for (int p = 1; p < H; p++) to[x][p] = to[to[x][p - 1]][p - 1];
    }
}

int lca(int a, int b) {  // 最近公共祖先，和第 73 章一样
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int p = 0; p < H; p++)
        if (d >> p & 1) a = to[a][p];
    if (a == b) return a;
    for (int p = H - 1; p >= 0; p--)
        if (to[a][p] != to[b][p]) a = to[a][p], b = to[b][p];
    return to[a][0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) cin >> e[i].u >> e[i].v >> e[i].w;
    build();
    int q;
    cin >> q;
    while (q--) {
        int x, y;
        cin >> x >> y;
        if (find(x) != find(y)) cout << "impossible\n";  // 不在同一棵树里，怎么都走不到
        else cout << w[lca(x, y)] << "\n";
    }
    return 0;
}
