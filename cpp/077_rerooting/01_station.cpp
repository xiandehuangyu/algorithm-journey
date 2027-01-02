// n 个点连成一棵树。选一个点当根，让所有点的深度加起来最大，选谁？深度就是离根几条边。有好几个的时候，输出编号最小的
// 对应原库：class123/Code01_MaximizeSumOfDeeps1.java、class123/Code01_MaximizeSumOfDeeps2.java
// 测试链接：https://www.luogu.com.cn/problem/P3478
//
// 输入：第一行 n（最大 1000000）；下面 n - 1 行，每行两个连着的点
// 输出：选哪个点
// 样例输入：
// 8
// 1 4
// 5 6
// 4 5
// 6 7
// 6 8
// 2 4
// 3 4
// 样例输出：
// 7

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;
// 链式前向星，讲解在第 41 章。有 100 万个点，用 vector 存要慢一倍多，时间就很紧了
int head[N], nxt[N * 2], ver[N * 2], tot;
int q[N], len;              // 从上往下的顺序
int par[N], dep[N], sz[N];  // 父亲、离 1 几条边、子树里有几个点
long long all[N];           // all[u]：u 当根的时候，所有点的深度加起来

void add(int u, int v) {
    ver[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        add(x, y);
        add(y, x);
    }
    q[len++] = 1;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        all[1] += dep[u];  // 先拿 1 当根，直接加
        for (int e = head[u]; e; e = nxt[e]) {
            int v = ver[e];
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            q[len++] = v;
        }
    }
    for (int i = n - 1; i >= 0; i--) {  // 从下往上，数每棵子树有几个点
        int u = q[i];
        sz[u]++;
        sz[par[u]] += sz[u];
    }
    int best = 1;
    for (int i = 1; i < n; i++) {  // 从上往下，把根从父亲换到 v
        int v = q[i];
        // v 的子树里，每个点都近了 1 步；别的点，都远了 1 步
        all[v] = all[par[v]] - sz[v] + (n - sz[v]);
        if (all[v] > all[best] || (all[v] == all[best] && v < best)) best = v;
    }
    cout << best << "\n";
    return 0;
}
