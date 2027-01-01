// n 个城市，m 条路，有的单向，有的双向。每个城市有一个水晶球的价格。从 1 号走到 n 号，随便走，可以重复走。
// 路上最多买一次、卖一次，先买后卖。最多赚多少？赚不到就是 0
// 对应原库：class190/Code04_OptimalTrade1.java、class190/Code04_OptimalTrade2.java
// 测试链接：https://www.luogu.com.cn/problem/P1073
//
// 输入：第一行 n（最大 10 万）、m（最大 50 万）；第二行 n 个价格（最多 100）；后面 m 行，每行 x y z：
//       z 是 1，路从 x 到 y；z 是 2，两边都能走。保证从 1 号能走到 n 号
// 输出：最多赚多少
// 样例输入：
// 5 5
// 4 3 5 6 1
// 1 2 1
// 1 4 1
// 2 3 2
// 3 5 1
// 4 5 2
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, a[N];
vector<int> g[N], h[N];
int cur[N], dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
bool ok[N];   // ok[x]：从第 x 块能不能走到 n 号
int mn[N];    // 第 x 块里最便宜的价格
int mx[N];    // 第 x 块里最贵的价格；往后算的时候，变成从 x 出发、还能走到 n 号的路上最贵的
int best[N];  // best[x]：从第 x 块出发，走到 n 号，最多赚多少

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
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) {
        int x, y, z;
        cin >> x >> y >> z;
        g[x].push_back(y);
        if (z == 2) g[y].push_back(x);
    }
    tarjan(1);
    fill(mn, mn + N, INT_MAX);
    for (int u = 1; u <= n; u++) {
        int x = belong[u];
        if (!x) continue;
        mn[x] = min(mn[x], a[u]);
        mx[x] = max(mx[x], a[u]);
        for (int v : g[u])
            if (x != belong[v]) h[x].push_back(belong[v]);
    }
    ok[belong[n]] = true;
    for (int x = 1; x <= cnt; x++) {
        for (int y : h[x]) {
            if (!ok[y]) continue;  // 进了 y，就走不到 n 号了
            ok[x] = true;
            mx[x] = max(mx[x], mx[y]);
            best[x] = max(best[x], best[y]);  // 在后面买、在后面卖
        }
        if (ok[x]) best[x] = max(best[x], mx[x] - mn[x]);  // 在这一块买，在这里或者后面卖
    }
    cout << best[belong[1]] << "\n";
    return 0;
}
