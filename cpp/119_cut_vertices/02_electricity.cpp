// n 个点，编号 0 到 n-1，m 条边。互相走得到的，算一片。一定要拿走一个点，最多能剩下几片？
// 对应原库：class193/Code02_Electricity1.java、class193/Code02_Electricity2.java
// 测试链接：https://loj.ac/p/10103
//           http://poj.org/problem?id=2117
//
// 输入：好几组。每组第一行 n（最大 1 万）、m（最大 2 万）；后面 m 行，每行一条边的两头。读到 0 0 就结束
//       这些点不一定都连在一起，m 可能是 0
// 输出：每组一行，最多剩下几片
// 样例输入：
// 3 3
// 0 1
// 0 2
// 2 1
// 4 2
// 0 1
// 2 3
// 3 1
// 1 0
// 0 0
// 样例输出：
// 1
// 2
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 10005;

int n, m;
vector<int> g[N];
int dfn[N], low[N], tim;
int best;  // 拿走一个点，它那一片，最多会变成几片

void tarjan(int u, int s) {
    dfn[u] = low[u] = ++tim;
    int parts = (u != s);
    for (int v : g[u]) {
        if (!dfn[v]) {
            tarjan(v, s);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) parts++;
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
    best = max(best, parts);  // 不是割点也要比：拿走它，还是 1 片。自己一个点的，是 0 片
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n >> m && (n || m)) {  // m 可能是 0，所以要两个都是 0 才结束
        for (int u = 0; u < n; u++) {
            g[u].clear();
            dfn[u] = 0;
        }
        tim = best = 0;
        for (int i = 1; i <= m; i++) {
            int a, b;
            cin >> a >> b;
            g[a].push_back(b);
            g[b].push_back(a);
        }
        int cnt = 0;  // 原来有几片
        for (int u = 0; u < n; u++)
            if (!dfn[u]) {
                cnt++;
                tarjan(u, u);
            }
        cout << cnt - 1 + best << "\n";  // 有一片，变成了 best 片；别的都没动
    }
    return 0;
}
