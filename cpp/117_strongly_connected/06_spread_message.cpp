// n 个城市，m 条单向的路，消息沿着路传。至少在几个城市发布，所有的城市才都能收到？
// 对应原库：class189/Code05_NewsSpread1.java、class189/Code05_NewsSpread2.java
// 测试链接：https://www.luogu.com.cn/problem/P2002
//
// 输入：第一行 n（最大 10 万）、m（最大 50 万）；后面 m 行，每行 b e：一条从 b 到 e 的路。路可能重复，也可能 b = e
// 输出：至少在几个城市发布
// 样例输入：
// 5 4
// 1 2
// 2 1
// 2 3
// 5 1
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m;
vector<int> g[N];
int cur[N], dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
int in[N];  // in[x]：有几条路，从别的块走进第 x 块

void tarjan(int s) {
    vector<int> path = {s};  // 不用递归：可能是一条很长的链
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
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    for (int u = 1; u <= n; u++)
        for (int v : g[u])
            if (belong[u] != belong[v]) in[belong[v]]++;  // 块里面的路不算，只数跨过两块的
    int ans = 0;
    for (int x = 1; x <= cnt; x++)
        if (!in[x]) ans++;  // 没有人能传给它，只好在这里发布一次
    cout << ans << "\n";
    return 0;
}
