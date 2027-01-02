// 一棵有 n 个点的树。拿掉一个点，剩下的会断成几块。拿掉谁，最大的一块最小？有好几个的话，打印哪一个都行
// 对应原库：class120/Code01_BalancingAct1.java、class120/Code01_BalancingAct2.java
// 测试链接：https://cses.fi/problemset/task/2079
//
// 输入：第一行 n（最大 200000），下面 n - 1 行，每行两个点，中间有一条边
// 输出：拿掉谁
// 样例输入：
// 5
// 1 2
// 2 3
// 3 4
// 3 5
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
vector<int> g[N];
int par[N];  // 父亲
int sz[N];   // sz[u]：u 的子树有几个点，u 自己也算
int mx[N];   // mx[u]：拿掉 u 以后，最大的一块有几个点

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    // 拿 1 号当根，一层一层往下走，记下顺序
    vector<int> q = {1};
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        sz[u] = 1;
        for (int v : g[u])
            if (v != par[u]) {
                par[v] = u;
                q.push_back(v);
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
    cout << c << "\n";
    return 0;
}
