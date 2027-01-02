// 和 03_cow_gathering.cpp 是同一道题。写法 2：不找重心，直接看每条路要过几头牛
// 对应原库：class120/Code03_GreatCowGathering1.java、class120/Code03_GreatCowGathering2.java
// 测试链接：https://www.luogu.com.cn/problem/P2986
//
// 输入：第一行 n（最大 100000）；下面 n 行，每个农场有几头牛（0 到 1000）；下面 n - 1 行，每行两个农场、路有多长（0 到 1000）
// 输出：最少是多少
// 样例输入：
// 5
// 1
// 1
// 0
// 0
// 2
// 1 3 1
// 2 3 2
// 3 4 3
// 4 5 3
// 样例输出：
// 15

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
vector<pair<int, int>> g[N];
int par[N], sz[N];
int up[N];  // u 和父亲之间的路有多长

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, total = 0;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> sz[i];
        total += sz[i];
    }
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    vector<int> q = {1};
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (auto [v, w] : g[u])
            if (v != par[u]) {
                par[v] = u;
                up[v] = w;
                q.push_back(v);
            }
    }
    long long ans = 0;
    for (int i = n - 1; i > 0; i--) {
        int u = q[i];
        // 这条路把牛分成两边，总有一边要全部走过去。都去重心的话，走过去的正好是少的一边
        ans += (long long)up[u] * min(sz[u], total - sz[u]);
        sz[par[u]] += sz[u];
    }
    cout << ans << "\n";
    return 0;
}
