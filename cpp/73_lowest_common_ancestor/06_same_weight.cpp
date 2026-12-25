// 一棵有 n 个点的树，编号 0 到 n - 1，每条边上有一个数，1 到 26。每次问：从 a 走到 b，要让路上的数全都一样，最少改几条边？
// 每次问都是分开的，改了不会留到下一次
// 对应原库：class119/Code03_QueryPathMinimumChangesToSame.java
// 测试链接：https://leetcode.cn/problems/minimum-edge-weight-equilibrium-queries-in-a-tree/
//
// 输入：第一行 n（最大 10000）、m（最大 20000）；下面 n - 1 行，每行两个点、边上的数；下面 m 行，每行 a b
// 输出：一行 m 个数
// 样例输入：
// 8 4
// 1 2 6
// 1 3 4
// 2 4 6
// 2 5 3
// 3 6 6
// 3 0 8
// 7 0 2
// 4 6
// 0 4
// 6 5
// 7 4
// 样例输出：
// 1 2 2 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> minOperationsQueries(int n, vector<vector<int>>& edges, vector<vector<int>>& queries) {
    const int H = 14, W = 26;  // 最多往上走 9999 步，比 2 的 14 次方小
    vector<vector<pair<int, int>>> g(n);
    for (auto& e : edges) {
        g[e[0]].push_back({e[1], e[2]});
        g[e[1]].push_back({e[0], e[2]});
    }
    // 用 0 号当根。to[0] 里全是 0，也就是根的上面还是根，这样倍增也是对的，编号就不用加 1 了
    vector<array<int, H>> to(n);
    vector<array<int, W + 1>> cnt(n);  // cnt[u][w]：从根走到 u，路上有几条边写的是 w
    vector<int> dep(n), q = {0};
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (int p = 1; p < H; p++) to[u][p] = to[to[u][p - 1]][p - 1];
        for (auto [v, w] : g[u])
            if (v != to[u][0]) {
                to[v][0] = u;
                dep[v] = dep[u] + 1;
                cnt[v] = cnt[u];  // 走到 v 的路，就是走到 u 的路，再多一条边
                cnt[v][w]++;
                q.push_back(v);
            }
    }
    auto lca = [&](int a, int b) {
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
    };
    vector<int> ans;
    for (auto& ab : queries) {
        int a = ab[0], b = ab[1], x = lca(a, b), most = 0;
        for (int w = 1; w <= W; w++)
            most = max(most, cnt[a][w] + cnt[b][w] - 2 * cnt[x][w]);  // 从根到 x 的一段，两边都算进来了，减 2 次
        // 路上一共有几条边，留下最多的那一种，剩下的都要改
        ans.push_back(dep[a] + dep[b] - 2 * dep[x] - most);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> edges(n - 1, vector<int>(3)), queries(m, vector<int>(2));
    for (auto& e : edges) cin >> e[0] >> e[1] >> e[2];
    for (auto& e : queries) cin >> e[0] >> e[1];
    for (int x : minOperationsQueries(n, edges, queries)) cout << x << " ";
    cout << "\n";
    return 0;
}
