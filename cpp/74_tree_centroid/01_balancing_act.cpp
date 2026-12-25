// 一棵有 n 个点的树。拿掉一个点，剩下的会断成几块。拿掉谁，最大的一块最小？有好几个的话，选编号最小的
// 对应原库：class120/Code01_BalancingAct.java
// 测试链接：http://poj.org/problem?id=1655
//
// 输入：第一行有几组；每组第一行 n（最大 20000），下面 n - 1 行，每行两个点，中间有一条边
// 输出：每组一行，拿掉谁，最大的一块有几个点
// 样例输入：
// 2
// 7
// 1 2
// 1 3
// 2 4
// 2 5
// 4 6
// 4 7
// 8
// 1 2
// 1 3
// 2 4
// 2 5
// 4 6
// 4 7
// 7 8
// 样例输出：
// 2 3
// 2 4

// POJ 的编译器很老，不能用 bits/stdc++.h，也不能写 auto、for (int v : g[u])。所以这道题用老的写法
#include <algorithm>
#include <iostream>
using namespace std;

const int N = 20005;
int head[N], nxt[N * 2], to[N * 2], cnt;  // 链式前向星，讲解在第 41 章
int par[N];                               // 父亲
int sz[N];                                // sz[u]：u 的子树有几个点，u 自己也算
int mx[N];                                // mx[u]：拿掉 u 以后，最大的一块有几个点
int q[N];                                 // 从上往下走的顺序

void add(int u, int v) {
    to[++cnt] = v;
    nxt[cnt] = head[u];
    head[u] = cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        cnt = 0;
        for (int i = 1; i <= n; i++) {
            head[i] = 0;
            sz[i] = 1;
            mx[i] = 0;
        }
        for (int i = 1; i < n; i++) {
            int x, y;
            cin >> x >> y;
            add(x, y);
            add(y, x);
        }
        // 拿 1 号当根，一层一层往下走，记下顺序
        int len = 0;
        q[len++] = 1;
        for (int i = 0; i < len; i++) {
            int u = q[i];
            for (int e = head[u]; e; e = nxt[e])
                if (to[e] != par[u]) {
                    par[to[e]] = u;
                    q[len++] = to[e];
                }
        }
        // 倒着走，就是从下往上。走到 u 的时候，u 的孩子都已经算好了
        int c = 1;
        for (int i = n - 1; i >= 0; i--) {
            int u = q[i], p = par[u];
            mx[u] = max(mx[u], n - sz[u]);  // 上面的一块：除了 u 的子树，剩下的全部
            sz[p] += sz[u];                 // 根的父亲是 0 号，多算一个 0 号，不要紧
            mx[p] = max(mx[p], sz[u]);      // 下面的一块：拿掉 p 的话，u 的子树就是单独的一块
        }
        for (int u = 2; u <= n; u++)
            if (mx[u] < mx[c]) c = u;  // 一样大的不换，留下的就是编号最小的
        cout << c << " " << mx[c] << "\n";
    }
    return 0;
}
