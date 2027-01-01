// n 个间谍，有的能用钱收买，有的不能。A 手里有 B 的证据，控制了 A，就能控制 B
// 能不能控制所有的间谍？能的话，最少花多少钱？不能的话，控制不了的里面，编号最小的是谁？
// 对应原库：class189/Code07_Spy1.java、class189/Code07_Spy2.java
// 测试链接：https://www.luogu.com.cn/problem/P1262
//
// 输入：第一行 n（最大 3000）；第二行 p：有几个能收买；后面 p 行，每行是谁、要多少钱（最多 20000）；
//       接着一行 r（最大 8000）；后面 r 行，每行 A B：A 手里有 B 的证据
// 输出：能全部控制，打印 YES 和最少的钱；不能，打印 NO 和控制不了的最小编号。都是两行
// 样例输入：
// 3
// 2
// 1 10
// 2 100
// 2
// 1 3
// 2 3
// 样例输出：
// YES
// 110

#include <bits/stdc++.h>
using namespace std;

const int N = 3005, INF = INT_MAX;

int n, p, r;
int cost[N];  // 收买要多少钱，INF 是不能收买
vector<int> g[N];
int dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
int in[N], mn[N];  // 每一块：有几条边走进来，最便宜的是多少

void tarjan(int u) {
    dfn[u] = low[u] = ++tim;
    sta[++top] = u;
    for (int v : g[u]) {
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (!belong[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        cnt++;
        int v;
        do {
            v = sta[top--];
            belong[v] = cnt;
        } while (v != u);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> p;
    fill(cost, cost + N, INF);
    for (int i = 0; i < p; i++) {
        int u;
        cin >> u;
        cin >> cost[u];
    }
    cin >> r;
    for (int i = 0; i < r; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
    }
    for (int i = 1; i <= n; i++)
        if (cost[i] != INF && !dfn[i]) tarjan(i);  // 只从能收买的出发
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) {  // 所有能收买的都走不到它
            cout << "NO\n" << i << "\n";
            return 0;
        }
    fill(mn, mn + N, INF);
    for (int u = 1; u <= n; u++) {
        mn[belong[u]] = min(mn[belong[u]], cost[u]);
        for (int v : g[u])
            if (belong[u] != belong[v]) in[belong[v]]++;
    }
    int ans = 0;
    for (int x = 1; x <= cnt; x++)
        if (!in[x]) ans += mn[x];  // 没有人能带出这一块，只好在里面买一个最便宜的
    cout << "YES\n" << ans << "\n";
    return 0;
}
