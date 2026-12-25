// n 个点，n - 1 条老边连成一棵树，又加了 m 条新边。剪断一条老边和一条新边，让图断开，有几种剪法？
// 对应原库：class122/Code04_Network.java
// 测试链接：http://poj.org/problem?id=3417
//
// 输入：第一行 n m（最大都是 100000）；下面 n - 1 行，每行一条老边；下面 m 行，每行一条新边
// 输出：有几种剪法
// 样例输入：
// 9 2
// 1 2
// 1 3
// 2 4
// 2 5
// 3 6
// 4 7
// 4 8
// 7 9
// 9 5
// 7 2
// 样例输出：
// 10

// POJ 的编译器很老，不能用 bits/stdc++.h，也不能写 auto、for (int v : g[u])。所以这道题用老的写法
#include <algorithm>
#include <iostream>
using namespace std;

const int N = 100005, H = 17;
int head[N], nxt[N * 2], ver[N * 2], tot;  // 链式前向星，讲解在第 41 章
int dep[N], to[N][H], q[N];
int cnt[N];  // cnt[u]：u 和父亲之间的老边，被几条新边绕过去

void add(int u, int v) {
    ver[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int p = 0; p < H; p++)
        if (d >> p & 1) a = to[a][p];
    if (a == b) return a;
    for (int p = H - 1; p >= 0; p--)
        if (to[a][p] != to[b][p]) {
            a = to[a][p];
            b = to[b][p];
        }
    return to[a][0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        add(x, y);
        add(y, x);
    }
    int len = 0;
    q[len++] = 1;
    dep[1] = 1;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        for (int p = 1; p < H; p++) to[u][p] = to[to[u][p - 1]][p - 1];
        for (int e = head[u]; e; e = nxt[e]) {
            int v = ver[e];
            if (v == to[u][0]) continue;
            to[v][0] = u;
            dep[v] = dep[u] + 1;
            q[len++] = v;
        }
    }
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        cnt[a]++;
        cnt[b]++;
        cnt[lca(a, b)] -= 2;  // 数的是边。x 和父亲之间的边，两边上来的都不走，所以减 2
    }
    long long ans = 0;  // 最多 10 万 × 10 万 = 100 亿，原库用的 int 放不下
    for (int i = n - 1; i > 0; i--) {
        int u = q[i];
        if (cnt[u] == 0) ans += m;       // 剪断这条老边，就已经断开了，新边随便剪哪一条
        else if (cnt[u] == 1) ans += 1;  // 只有一条新边还连着，就剪它
        cnt[to[u][0]] += cnt[u];
    }
    cout << ans << "\n";
    return 0;
}
