// n 个点，m 条单向的边。挑一些点，要求挑出来的随便哪两个，都能从其中一个走到另一个，只能走挑出来的点
// 最多挑几个？挑得最多的办法有几种？
// 对应原库：class190/Code05_MaximumSemi1.java、class190/Code05_MaximumSemi2.java
// 测试链接：https://www.luogu.com.cn/problem/P2272
//
// 输入：第一行 n（最大 10 万）、m（最大 100 万）、X（最大 1 亿）；后面 m 行，每行 a b：一条从 a 到 b 的边，不重复
// 输出：第一行最多挑几个；第二行有几种办法，对 X 取余
// 样例输入：
// 6 6 20070603
// 1 2
// 2 1
// 1 3
// 2 4
// 5 6
// 6 4
// 样例输出：
// 3
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, X;
vector<int> g[N], h[N];
int cur[N], dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
int siz[N];   // 第 x 块有几个点
int best[N];  // best[x]：从第 x 块出发的一条路，最多有几个点
int ways[N];  // ways[x]：这么多个点的路，有几条
int seen[N];  // seen[y]：上一次算到 y，是给哪一块算的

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
    cin >> n >> m >> X;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    for (int u = 1; u <= n; u++) {
        siz[belong[u]]++;
        for (int v : g[u])
            if (belong[u] != belong[v]) h[belong[u]].push_back(belong[v]);
    }
    int ans = 0, num = 0;
    for (int x = 1; x <= cnt; x++) {
        if (h[x].empty()) ways[x] = 1 % X;  // 后面没有了，只有停在这里一种
        for (int y : h[x]) {
            if (seen[y] == x) continue;  // 输入的边不重复，缩成点以后会重复，同一个 y 只能算一次
            seen[y] = x;
            if (best[y] > best[x]) {
                best[x] = best[y];
                ways[x] = ways[y];
            } else if (best[y] == best[x]) {
                ways[x] = (ways[x] + ways[y]) % X;
            }
        }
        best[x] += siz[x];
        if (best[x] > ans) {
            ans = best[x];
            num = ways[x];
        } else if (best[x] == ans) {
            num = (num + ways[x]) % X;
        }
    }
    cout << ans << "\n" << num << "\n";
    return 0;
}
