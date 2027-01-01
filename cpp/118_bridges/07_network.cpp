// n 个点，m 条边，连在一起。有 q 次操作，每次加一条边，加完以后，问现在还有几条割边
// 对应原库：class191/Code06_Network1.java、class191/Code06_Network2.java
// 测试链接：https://acm.hdu.edu.cn/showproblem.php?pid=2460
// 测试链接：https://ac.nowcoder.com/acm/problem/51266
//
// 输入：好几组数据。每组第一行 n（最大 10 万）、m（最大 20 万）；后面 m 行，每行一条边；
//       再一行 q；后面 q 行，每行 x y，在 x 和 y 之间加一条边。最后一行 0 0，就没有了
// 输出：每组先打印"Case 第几组:"，再打印 q 行，每行是加完以后还有几条割边，最后空一行
// 样例输入：
// 3 2
// 1 2
// 2 3
// 2
// 1 2
// 1 3
// 4 4
// 1 2
// 2 1
// 2 3
// 1 4
// 2
// 1 2
// 3 4
// 0 0
// 样例输出：
// Case 1:
// 1
// 0
//
// Case 2:
// 2
// 0

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, q;
vector<pair<int, int>> g[N];
int cur[N], dfn[N], low[N], tim, from[N], sta[N], top, belong[N], cnt;
int fa[N];  // 缩成一棵树以后，第 x 块上面是哪一块。最上面的是 0
int f[N];   // 并查集：加了边，并成一块的，用最上面的那一块当代表

void tarjan(int s) {
    vector<int> path = {s};
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
        if (cur[u] < (int)g[u].size()) {
            auto [v, i] = g[u][cur[u]++];
            if (i == from[u]) continue;
            if (!dfn[v]) {
                from[v] = i;
                path.push_back(v);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
            continue;
        }
        if (dfn[u] == low[u]) {
            cnt++;
            int v;
            do {
                v = sta[top--];
                belong[v] = cnt;
            } while (v != u);
        }
        path.pop_back();
        if (!path.empty()) low[path.back()] = min(low[path.back()], low[u]);
    }
}

int find(int x) {
    while (x != f[x]) x = f[x] = f[f[x]];
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int t = 1; cin >> n >> m && n; t++) {
        for (int u = 1; u <= n; u++) {
            g[u].clear();
            cur[u] = dfn[u] = low[u] = from[u] = belong[u] = fa[u] = 0;
            f[u] = u;
        }
        tim = cnt = 0;
        for (int i = 1; i <= m; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back({v, i});
            g[v].push_back({u, i});
        }
        tarjan(1);
        for (int u = 1; u <= n; u++)
            for (auto [v, i] : g[u])
                if (belong[u] < belong[v]) fa[belong[u]] = belong[v];  // 割边的两头，先分好的在下面

        int ans = cnt - 1;  // 缩成一棵树，cnt 个点，就有 cnt - 1 条边，每条都是割边
        cin >> q;
        cout << "Case " << t << ":\n";
        while (q--) {
            int a, b;
            cin >> a >> b;
            int x = find(belong[a]), y = find(belong[b]);
            while (x != y) {             // 往上走，走过的割边，就不再是割边了
                if (x > y) swap(x, y);   // 编号小的，不可能在另一个的上面，就让它往上走
                x = f[x] = find(fa[x]);  // 和上面的并成一块，下次就不会再走这一条了
                ans--;
            }
            cout << ans << "\n";
        }
        cout << "\n";
    }
    return 0;
}
