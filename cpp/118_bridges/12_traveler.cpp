// n 个景点，m 条路，连在一起，每个景点有一个美观度。有 q 次旅行，每次给 x、y，把从 x 到 y 所有的走法都走一遍，
// 一种走法里，同一条路只能走一次，景点可以重复去。最后去过的景点，美观度加起来是多少？去过好几次也只算一次
// 对应原库：class192/Code05_Traveler1.java、class192/Code05_Traveler2.java
// 测试链接：https://www.luogu.com.cn/problem/P7924
//
// 输入：第一行 n（最大 50 万）、m（最大 200 万）；第二行 n 个美观度（1 到 100）；后面 m 行，每行一条路；
//       再一行 q（最大 100 万）；后面 q 行，每行 x y
// 输出：美观度加起来是多少
// 样例输入：
// 5 5
// 1 2 3 4 5
// 1 2
// 2 3
// 1 4
// 4 3
// 3 5
// 3
// 1 2
// 1 4
// 1 3
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, H = 19;  // 一段最长 499999 格，不到 2 的 19 次方，所以 p 是 0 到 18

int n, m, q, a[N];
vector<pair<int, int>> g[N];
int cur[N], dfn[N], low[N], tim, from[N], sta[N], top, belong[N], cnt;
int pre[N];    // 第一次走到 u，是从哪个点来的
int mx[H][N];  // mx[0][i]：第 i 个走到的点，它的 pre 在哪一块。mx[p][i]：从第 i 格开始，2 的 p 次方格里最大的
int fa[N];     // 缩成一棵树以后，第 x 块上面是哪一块。最上面的是 0
int sum[N];    // 第 x 块里的美观度，加起来
int cover[N];  // 第 x 块，有几次旅行去过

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
                pre[v] = u;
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

// u 的那一块，和 v 的那一块，最近的公共祖先是哪一块
int lca(int u, int v) {
    if (u == v) return belong[u];
    int l = dfn[u], r = dfn[v];
    if (l > r) swap(l, r);
    l++;
    int p = __lg(r - l + 1);
    return max(mx[p][l], mx[p][r - (1 << p) + 1]);  // 越在上面的块，编号越大，所以取最大的
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int u = 1; u <= n; u++) cin >> a[u];
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    tarjan(1);
    for (int u = 1; u <= n; u++) {
        int x = belong[u];
        sum[x] += a[u];
        mx[0][dfn[u]] = belong[pre[u]];
        if (x != belong[pre[u]]) fa[x] = belong[pre[u]];  // 从上面的块，第一次走进 x 这一块
    }
    for (int p = 1; (1 << p) <= n; p++)
        for (int i = 1; i + (1 << p) - 1 <= n; i++)
            mx[p][i] = max(mx[p - 1][i], mx[p - 1][i + (1 << (p - 1))]);

    cin >> q;
    while (q--) {
        int u, v;
        cin >> u >> v;
        int z = lca(u, v);
        cover[belong[u]]++, cover[belong[v]]++;
        cover[z]--, cover[fa[z]]--;
    }
    int ans = 0;
    for (int x = 1; x <= cnt; x++) {  // 下面的编号都小，轮到 x，下面的都加上来了
        if (cover[x]) ans += sum[x];
        cover[fa[x]] += cover[x];
    }
    cout << ans << "\n";
    return 0;
}
