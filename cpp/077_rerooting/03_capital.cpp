// n 个城市，n - 1 条路，都是单向的，不管方向的话正好连成一棵树。选一个首都，要能从首都走到每个城市，不行的路就要翻过来。
// 最少翻几条？哪些城市当首都，翻的最少？
// 对应原库：class123/Code03_ChooseCapital.java
// 测试链接：https://www.luogu.com.cn/problem/CF219D
//
// 输入：第一行 n（最大 200000）；下面 n - 1 行，每行 s t，表示有一条从 s 到 t 的路
// 输出：第一行，最少翻几条；第二行，可以当首都的城市，从小到大
// 样例输入：
// 8
// 4 1
// 2 4
// 3 4
// 4 5
// 5 6
// 7 6
// 8 6
// 样例输出：
// 3
// 2 3

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
vector<pair<int, int>> g[N];  // {另一头, 从这里走过去，要不要翻}。1 是要翻，0 是不用
vector<int> q;
int par[N], turn[N];  // 父亲、从父亲走到这里，要不要翻
int all[N];           // all[u]：u 当首都，一共要翻几条

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int s, t;
        cin >> s >> t;
        g[s].push_back({t, 0});
        g[t].push_back({s, 1});  // 从 t 走到 s，方向反了，要翻
    }
    q = {1};
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        all[1] += turn[u];  // 先拿 1 当首都，直接数
        for (auto [v, w] : g[u])
            if (v != par[u]) {
                par[v] = u;
                turn[v] = w;
                q.push_back(v);
            }
    }
    int best = all[1];
    for (int i = 1; i < n; i++) {
        int v = q[i];
        // 首都从父亲换到 v，只有中间这条路，要走的方向反过来了。本来要翻，现在不用翻；本来不用翻，现在要翻
        all[v] = all[par[v]] + (turn[v] ? -1 : 1);
        best = min(best, all[v]);
    }
    cout << best << "\n";
    for (int u = 1; u <= n; u++)
        if (all[u] == best) cout << u << " ";
    cout << "\n";
    return 0;
}
