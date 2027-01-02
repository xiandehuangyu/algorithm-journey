// n 个城市连成一棵树，每条路有长度。选一条路，长度不超过 s，在这条路上的每个城市都建消防站。离消防站最远的城市，最近能有多近？
// 对应原库：class121/Code05_FireFighting1.java、class121/Code05_FireFighting2.java
// 测试链接：https://www.luogu.com.cn/problem/P2491
//
// 输入：第一行 n s（n 最大 300000）；下面 n - 1 行，每行两个城市、中间的路有多长（0 到 1000）
// 输出：最远的城市，离消防站有多远
// 样例输入：
// 9 6
// 1 2 3
// 2 3 2
// 3 4 4
// 4 5 2
// 5 6 3
// 2 7 3
// 4 8 5
// 3 9 2
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 300005;
vector<pair<int, int>> g[N];
vector<int> q;
int par[N], dis[N], hang[N];
bool on[N];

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
    int n, s;
    cin >> n >> s;
    for (int i = 1; i < n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    int a = far(1), b = far(a);
    vector<int> p;  // 直径上的每个城市，离 a 有多远。从近到远
    for (int u = b; u; u = par[u]) {
        on[u] = true;
        p.push_back(dis[u]);
    }
    reverse(p.begin(), p.end());
    int side = 0;  // 直径旁边挂着的，最深有多深
    for (int i = n - 1; i > 0; i--) {
        int v = q[i], u = par[v];
        if (on[v]) continue;
        hang[u] = max(hang[u], hang[v] + dis[v] - dis[u]);
        if (on[u]) side = max(side, hang[u]);
    }
    int best = INT_MAX, k = p.size();
    for (int l = 0, r = 0; l < k; l++) {  // 选直径上的第 l 个到第 r 个。l 往右走，r 也只会往右走
        while (r + 1 < k && p[r + 1] - p[l] <= s) r++;
        best = min(best, max(p[l], p[k - 1] - p[r]));  // 两头剩下的，长的那一头
    }
    cout << max(best, side) << "\n";
    return 0;
}
