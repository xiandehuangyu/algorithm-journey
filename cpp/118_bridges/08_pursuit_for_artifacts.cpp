// n 个岛，m 座桥，连在一起，有的桥上有宝物。从 s 走到 t，每座桥最多走一次，路上能不能拿到一个宝物？
// 对应原库：class192/Code01_PursuitArtifacts1.java、class192/Code01_PursuitArtifacts2.java
// 测试链接：https://www.luogu.com.cn/problem/CF652E
//
// 输入：第一行 n、m（都是最大 30 万，m 可以是 0）；后面 m 行，每行 a b z，z 是 1，这座桥上有宝物，是 0 就没有；
//       最后一行 s t
// 输出：能就打印 YES，不能就打印 NO
// 样例输入：
// 6 7
// 1 2 0
// 2 3 0
// 3 1 0
// 3 4 1
// 4 5 0
// 5 6 0
// 6 4 0
// 1 6
// 样例输出：
// YES

#include <bits/stdc++.h>
using namespace std;

const int N = 300005;

int n, m, a[N], b[N], z[N];
vector<pair<int, int>> g[N];
int cur[N], dfn[N], low[N], tim, from[N], sta[N], top, belong[N], cnt;
int fa[N];     // 缩成一棵树以后，第 x 块上面是哪一块。最上面的是 0
bool good[N];  // 第 x 块里面，和它上面的那条割边，有没有宝物

void tarjan(int root) {
    vector<int> path = {root};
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> a[i] >> b[i] >> z[i];
        g[a[i]].push_back({b[i], i});
        g[b[i]].push_back({a[i], i});
    }
    int s, t;
    cin >> s >> t;
    tarjan(s);  // 从 s 出发，s 的那一块就在最上面，从 t 一直往上走，就走到了
    for (int i = 1; i <= m; i++) {
        int x = belong[a[i]], y = belong[b[i]];
        if (x > y) swap(x, y);  // 先分好的在下面，编号小
        if (x != y) fa[x] = y;
        if (z[i]) good[x] = true;  // x 和 y 一样，在块里面；不一样，是 x 上面的割边
    }
    bool ok = false;
    for (int x = belong[t]; x; x = fa[x]) ok |= good[x];
    cout << (ok ? "YES" : "NO") << "\n";
    return 0;
}
