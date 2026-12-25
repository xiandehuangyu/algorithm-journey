// n 个点连成一棵树，每条边是一根水管，有最大流量。选一个点当水源，水从别的叶子（只连着一根水管的点）流走。最多能流多少？
// 对应原库：class123/Code04_MaximizeFlow1.java、class123/Code04_MaximizeFlow2.java
// 测试链接：http://poj.org/problem?id=3585
//
// 输入：第一行 t，有几组。每组：第一行 n（最大 200000）；下面 n - 1 行，每行两个点、中间的水管最多流多少
// 输出：每组一行，最多能流多少
// 样例输入：
// 1
// 5
// 1 2 11
// 1 4 13
// 3 4 5
// 4 5 10
// 样例输出：
// 26

// POJ 的编译器很老，不能用 bits/stdc++.h，也不能写 auto、for (int v : g[u])。所以这道题用老的写法
#include <algorithm>
#include <iostream>
using namespace std;

const int N = 200005;
// 链式前向星，讲解在第 41 章。cap 是这根水管最多流多少
int head[N], nxt[N * 2], ver[N * 2], cap[N * 2], tot;
int deg[N];               // 连着几根水管。1 就是叶子
int q[N], par[N], up[N];  // 从上往下的顺序、父亲、和父亲之间的水管最多流多少
long long sum[N];         // sum[u]：从 u 往下，每个孩子能流走的，加起来
long long in[N];          // in[v]：从父亲流进 v 这一边，最多流多少
long long all[N];         // all[u]：u 当水源，最多流多少

void add(int u, int v, int w) {
    ver[++tot] = v;
    cap[tot] = w;
    nxt[tot] = head[u];
    head[u] = tot;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        fill(head, head + n + 1, 0);
        fill(deg, deg + n + 1, 0);
        fill(sum, sum + n + 1, 0);
        tot = 0;
        for (int i = 1; i < n; i++) {
            int x, y, w;
            cin >> x >> y >> w;
            add(x, y, w);
            add(y, x, w);
            deg[x]++;
            deg[y]++;
        }
        int len = 0;
        q[len++] = 1;
        par[1] = 0;
        for (int i = 0; i < len; i++) {
            int u = q[i];
            for (int e = head[u]; e; e = nxt[e]) {
                int v = ver[e];
                if (v == par[u]) continue;
                par[v] = u;
                up[v] = cap[e];
                q[len++] = v;
            }
        }
        for (int i = n - 1; i > 0; i--) {
            int v = q[i];
            in[v] = up[v];                               // v 是叶子：水到了就能流走，只看水管有多粗
            if (deg[v] > 1) in[v] = min(in[v], sum[v]);  // 不是叶子：还要看从 v 往下，能流走多少
            sum[par[v]] += in[v];
        }
        long long ans = all[1] = sum[1];
        for (int i = 1; i < n; i++) {
            int v = q[i], u = par[v];
            long long back = up[v];  // 反过来，从 v 流进 u 那一边，最多流多少
            // u 当水源能流走的，去掉 v 这一边，就是从 u 流到别的地方的。u 是叶子的话，水到了就能流走
            if (deg[u] > 1) back = min(back, all[u] - in[v]);
            all[v] = sum[v] + back;
            ans = max(ans, all[v]);
        }
        cout << ans << "\n";
    }
    return 0;
}
