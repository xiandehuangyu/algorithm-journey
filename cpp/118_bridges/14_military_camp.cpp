// n 座城，m 条路，连在一起。选一些城建军营，至少一座；再选一些路派兵看守，可以一条也不选。
// 敌人会切断一条路，看守的切不断。不管切断哪一条，军营之间都要还能互相走到。有几种选法？除以 1000000007 的余数
// 对应原库：class192/Code07_MilitaryCamp1.java、class192/Code07_MilitaryCamp2.java
// 测试链接：https://www.luogu.com.cn/problem/P8867
//
// 输入：第一行 n（最大 50 万）、m（最大 100 万）；后面 m 行，每行一条路。没有两条一样的路，也没有自己连自己的
// 输出：有几种选法，除以 1000000007 的余数
// 样例输入：
// 4 4
// 1 2
// 2 3
// 3 1
// 1 4
// 样例输出：
// 184

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, M = 1000005, MOD = 1000000007;

int n, m;
vector<pair<int, int>> g[N];
int cur[N], dfn[N], low[N], tim, from[N], sta[N], top, belong[N], cnt;
int fa[N];        // 缩成一棵树以后，第 x 块上面是哪一块
int siz[N];       // 第 x 块里有几座城
int e[N];         // 第 x 块下面，一共有几条割边
long long dp[N];  // 只看第 x 块和它下面的：至少一座军营，而且都顺着看守的割边连到了 x，有几种选法
long long pow2[M];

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
                siz[cnt]++;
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
        int u, v;
        cin >> u >> v;
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    tarjan(1);
    for (int u = 1; u <= n; u++)
        for (auto [v, i] : g[u])
            if (belong[u] < belong[v]) fa[belong[u]] = belong[v];

    pow2[0] = 1;
    for (int i = 1; i < M; i++) pow2[i] = pow2[i - 1] * 2 % MOD;
    for (int x = 1; x <= cnt; x++) dp[x] = pow2[siz[x]] - 1;  // 下面的都还没有接上来：x 里至少选一座

    long long ans = 0;
    for (int x = 1; x < cnt; x++) {  // 下面的编号都小，轮到 x，下面的都接上来了
        // 军营往上，最高只连到 x：上面的割边没有看守，x 下面的已经算在 dp[x] 里，剩下的割边随便
        ans = (ans + dp[x] * pow2[cnt - 1 - e[x] - 1]) % MOD;
        // 把 x 接到上面的 y：
        int y = fa[x];
        dp[y] = (dp[y] * pow2[e[x] + 1]   // x 这边没有军营，割边都随便
                 + pow2[e[y]] * dp[x]     // 只有 x 这边有，连着 x 和 y 的割边要看守
                 + dp[y] * dp[x]) % MOD;  // 两边都有，也要看守
        e[y] += e[x] + 1;
    }
    ans = (ans + dp[cnt]) % MOD;
    cout << ans * pow2[m - (cnt - 1)] % MOD << "\n";  // 不是割边的路，看不看守都行
    return 0;
}
