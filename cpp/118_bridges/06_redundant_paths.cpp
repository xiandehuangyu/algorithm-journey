// n 个牧场，m 条路，连在一起。要让随便两个牧场之间，都有两条没有公共的路的走法，至少再修几条路？
// 对应原库：class191/Code07_RedundantPaths1.java、class191/Code07_RedundantPaths2.java
// 测试链接：https://www.luogu.com.cn/problem/P2860
//
// 输入：第一行 n（最大 5000）、m（最大 1 万）；后面 m 行，每行一条路的两头。两个牧场之间，可能不止一条路
// 输出：至少再修几条
// 样例输入：
// 7 7
// 1 2
// 2 3
// 3 4
// 2 5
// 4 5
// 5 6
// 5 7
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 5005, M = 10005;

int n, m, a[M], b[M];
vector<pair<int, int>> g[N];
int dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
int deg[N];  // 缩成点以后，第 x 块连着几条边

void tarjan(int u, int e) {  // e：走几号边过来的。点不多，用递归
    dfn[u] = low[u] = ++tim;
    sta[++top] = u;
    for (auto [v, i] : g[u]) {
        if (i == e) continue;
        if (!dfn[v]) {
            tarjan(v, i);
            low[u] = min(low[u], low[v]);
        } else {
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
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> a[i] >> b[i];
        g[a[i]].push_back({b[i], i});
        g[b[i]].push_back({a[i], i});
    }
    tarjan(1, 0);
    for (int i = 1; i <= m; i++) {
        int x = belong[a[i]], y = belong[b[i]];
        if (x != y) deg[x]++, deg[y]++;  // 两头不在同一块，就是割边，缩成点以后还在
    }
    int leaf = count(deg + 1, deg + cnt + 1, 1);
    cout << (leaf + 1) / 2 << "\n";  // 叶子两个两个地连，剩一个，再修一条
    return 0;
}
