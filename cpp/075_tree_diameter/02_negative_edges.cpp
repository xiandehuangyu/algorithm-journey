// 一棵有 n 个点的树，每条边有长度，长度可能是负的。选两个点，它们之间的路，长度加起来最大是多少？
// 对应原库：class121/Code01_Diameter2.java、class121/Code01_Diameter3.java
// 测试链接：https://www.luogu.com.cn/problem/U81904
//
// 输入：第一行 n（最大 500000）；下面 n - 1 行，每行两个点、中间的边有多长
// 输出：最大是多少
// 样例输入：
// 7
// 1 2 -3
// 2 3 2
// 2 4 4
// 1 5 1
// 5 6 -2
// 5 7 2
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;
vector<pair<int, int>> g[N];
int par[N], up[N];  // up[u]：u 和父亲之间的边有多长
long long down[N];  // down[u]：从 u 开始，只往下走，最长是多少。可以一步也不走，所以至少是 0

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    vector<int> q = {1};  // 从上往下的顺序
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (auto [v, w] : g[u])
            if (v != par[u]) {
                par[v] = u;
                up[v] = w;
                q.push_back(v);
            }
    }
    long long ans = n == 1 ? 0 : LLONG_MIN;  // 只有一个点，没有路。不然的话，至少要走一条边
    for (int i = n - 1; i > 0; i--) {        // 倒着走，孩子一定比父亲先算好
        int v = q[i], u = par[v];
        long long x = down[v] + up[v];  // 从 u 出发，走到 v 这边，最长是多少
        // 现在的 down[u]，是前面来过的孩子里最长的。接上 v 这边的，就是在 u 拐弯的一条路
        // 所以要先更新答案，再更新 down[u]
        ans = max(ans, down[u] + x);
        down[u] = max(down[u], x);
    }
    cout << ans << "\n";
    return 0;
}
