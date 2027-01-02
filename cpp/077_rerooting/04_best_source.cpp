// n 个点连成一棵树，每条边是一根水管，有最大流量。选一个点当水源，水从别的叶子（只连着一根水管的点）流走。最多能流多少？
// 对应原库：class123/Code04_MaximizeFlow1.java、class123/Code04_MaximizeFlow2.java
// 测试链接：https://www.luogu.com.cn/problem/P10974
// 测试链接：https://ac.nowcoder.com/acm/problem/51180
//
// 输入：第一行 t，有几组。每组：第一行 n；下面 n - 1 行，每行两个点、中间的水管最多流多少
//       所有的 n 加起来，最大 200000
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

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
vector<pair<int, int>> g[N];  // {另一头, 这根水管最多流多少}
int par[N], up[N];            // 父亲、和父亲之间的水管最多流多少
long long sum[N];             // sum[u]：从 u 往下，每个孩子能流走的，加起来
long long in[N];              // in[v]：从父亲流进 v 这一边，最多流多少
long long all[N];             // all[u]：u 当水源，最多流多少

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        for (int u = 1; u <= n; u++) {
            g[u].clear();
            sum[u] = 0;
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
        for (int i = n - 1; i > 0; i--) {
            int v = q[i];
            in[v] = up[v];                                    // v 是叶子：水到了就能流走，只看水管有多粗
            if (g[v].size() > 1) in[v] = min(in[v], sum[v]);  // 不是叶子：还要看从 v 往下，能流走多少
            sum[par[v]] += in[v];
        }
        long long ans = all[1] = sum[1];
        for (int i = 1; i < n; i++) {
            int v = q[i], u = par[v];
            long long back = up[v];  // 反过来，从 v 流进 u 那一边，最多流多少
            // u 当水源能流走的，去掉 v 这一边，就是从 u 流到别的地方的。u 是叶子的话，水到了就能流走
            if (g[u].size() > 1) back = min(back, all[u] - in[v]);
            all[v] = sum[v] + back;
            ans = max(ans, all[v]);
        }
        cout << ans << "\n";
    }
    return 0;
}
