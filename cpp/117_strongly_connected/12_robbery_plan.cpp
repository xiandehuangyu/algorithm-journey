// n 个路口，m 条单向的路，每个路口有一些钱，有的路口有酒吧。从 s 出发，随便走，可以重复走，每个路口的钱只拿一次，
// 最后要停在有酒吧的路口。最多拿多少钱？
// 对应原库：class190/Code03_RobberyPlan1.java、class190/Code03_RobberyPlan2.java
// 测试链接：https://www.luogu.com.cn/problem/P3627
//
// 输入：第一行 n、m（最大 50 万）；后面 m 行，每行一条路的起点、终点；再后面 n 行，每个路口有多少钱（最多 4000）；
//       接着一行 s p，p 是有几个酒吧；最后一行 p 个数，酒吧在哪些路口。保证至少能走到一个酒吧
// 输出：最多拿多少钱
// 样例输入：
// 6 7
// 1 2
// 2 3
// 3 5
// 2 4
// 4 1
// 2 6
// 6 5
// 10
// 12
// 8
// 16
// 1
// 5
// 1 4
// 4 3 5 6
// 样例输出：
// 47

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;
const long long INF = 1e18;

int n, m, s, p;
int a[N];
bool bar[N];  // 路口有没有酒吧
vector<int> g[N], h[N];
int cur[N], dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
long long sum[N];   // 第 x 块一共有多少钱
bool has[N];        // 第 x 块里有没有酒吧
long long best[N];  // best[x]：从第 x 块出发，最后停在酒吧，最多拿多少。走不到酒吧是 -INF

void tarjan(int st) {
    vector<int> path = {st};  // 不用递归：可能是一条 50 万个点的链
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
        if (cur[u] < (int)g[u].size()) {
            int v = g[u][cur[u]++];
            if (!dfn[v]) path.push_back(v);
            else if (!belong[v]) low[u] = min(low[u], dfn[v]);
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    for (int i = 1; i <= n; i++) cin >> a[i];
    cin >> s >> p;
    for (int i = 0; i < p; i++) {
        int x;
        cin >> x;
        bar[x] = true;
    }
    tarjan(s);  // 从 s 走不到的路口，不用管
    for (int u = 1; u <= n; u++) {
        if (!belong[u]) continue;
        sum[belong[u]] += a[u];
        if (bar[u]) has[belong[u]] = true;
        for (int v : g[u])
            if (belong[u] != belong[v]) h[belong[u]].push_back(belong[v]);
    }
    for (int x = 1; x <= cnt; x++) {
        best[x] = has[x] ? 0 : -INF;  // 有酒吧，才能停在这一块
        for (int y : h[x]) best[x] = max(best[x], best[y]);
        best[x] += sum[x];
    }
    cout << best[belong[s]] << "\n";
    return 0;
}
