// 一棵有 n 个点的树，每条边有长度，都是正的。直径有多长？有几条边，是每一条直径都要经过的？
// 对应原库：class121/Code02_DiameterAndCommonEdges1.java、class121/Code02_DiameterAndCommonEdges2.java
// 测试链接：https://www.luogu.com.cn/problem/P3304
//
// 输入：第一行 n（最大 200000）；下面 n - 1 行，每行两个点、中间的边有多长（最大 10 亿）
// 输出：两行，直径有多长；有几条边
// 样例输入：
// 9
// 1 2 3
// 2 3 2
// 3 4 4
// 4 5 2
// 5 6 3
// 2 7 3
// 4 8 5
// 3 9 2
// 样例输出：
// 14
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
vector<pair<int, int>> g[N];
vector<int> q;  // 走过去的顺序
int par[N];
long long dis[N];
bool on[N];         // 在不在直径上
long long hang[N];  // hang[u]：从 u 开始往下走，不走直径，最远能走多远

int far(int s) {
    q = {s};
    par[s] = dis[s] = 0;
    int best = s;
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        if (dis[u] > dis[best]) best = u;
        for (auto [v, w] : g[u])
            if (v != par[u]) {
                par[v] = u;
                dis[v] = dis[u] + w;
                q.push_back(v);
            }
    }
    return best;
}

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
    int a = far(1), b = far(a);  // 随便找一条直径，两头是 a 和 b。现在 a 是根
    long long len = dis[b];
    for (int u = b; u; u = par[u]) on[u] = true;
    for (int i = n - 1; i > 0; i--) {
        int v = q[i], u = par[v];
        if (!on[v]) hang[u] = max(hang[u], hang[v] + dis[v] - dis[u]);  // 直径上的点，不往上交
    }
    int l = a, r = b;
    for (int u = b; u != a; u = par[u]) {
        if (hang[u] == len - dis[u]) r = u;      // 从 u 到 b 的一段，可以换掉。越往后越靠近 a，留下最后一个
        if (hang[u] == dis[u] && l == a) l = u;  // 从 a 到 u 的一段，可以换掉。第一个碰到的，就是离 a 最远的
    }
    int cnt = 0;
    for (int u = r; u != l; u = par[u]) cnt++;  // 剩下中间的一段，每条直径都要走
    cout << len << "\n" << cnt << "\n";
    return 0;
}
