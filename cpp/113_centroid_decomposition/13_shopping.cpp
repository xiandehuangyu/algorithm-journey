// n 个商店连成一棵树，第 i 个商店只卖第 i 种东西：喜欢的程度 val，价钱 cost，一共有 num 件。
// 买过东西的商店，要连成一片：在两个店买了东西，这两个店中间的每一个店，也都要买。
// 有 m 元，喜欢的程度加起来，最多是多少？
// 对应原库：class184/Code04_Shopping1.java、class184/Code04_Shopping2.java
// 测试链接：https://www.luogu.com.cn/problem/P6326
//
// 输入：第一行有几组（最多 5）；每组第一行 n m（最大 500、4000），后面三行，每行 n 个数，是 val、cost、num
//       （val 最大 4000，cost 在 1 到 m 之间，num 在 1 到 2500 之间），再 n - 1 行每行一条边
// 输出：每组一行
// 样例输入：
// 1
// 3 2
// 1 2 3
// 1 1 1
// 1 2 1
// 1 2
// 1 3
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 505, M = 4005;

int n, m, val[N], cost[N], num[N];
int ans;
int siz[N], fa[N], q[N];
bool del[N];
vector<int> g[N];
int cnt, who[N], last[N];  // dfn 序：第 i 个是谁，它的子树到第几个为止
int dp[N][M];              // dp[i][j]：只看第 i 个和后面的，当成父亲都买过了，最多花 j 元，喜欢的程度最多是多少

int centroid(int s) {
    int len = 0;
    q[len++] = s, fa[s] = 0;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (int v : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u;
            q[len++] = v;
        }
    }
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

void dfs(int u, int p) {  // n 最大 500，递归不会太深
    int i = ++cnt;
    who[i] = u;
    for (int v : g[u])
        if (v != p && !del[v]) dfs(v, u);
    last[i] = cnt;
}

void solve(int s) {
    int c = centroid(s);
    cnt = 0;
    dfs(c, 0);  // 拿 c 当根：买过的店里有 c，别的店要买，父亲就一定要买
    fill(dp[cnt + 1], dp[cnt + 1] + m + 1, 0);
    for (int i = cnt; i >= 1; i--) {
        int u = who[i];
        // 在 u 买。先买一件，孩子才能买
        for (int j = 0; j <= m; j++) dp[i][j] = j >= cost[u] ? dp[i + 1][j - cost[u]] + val[u] : 0;
        // 剩下的 num - 1 件，分成 1、2、4…… 件一包，每一包要么买，要么不买
        for (int k = 1, rest = num[u] - 1; rest > 0; rest -= k, k *= 2) {
            int x = min(k, rest);
            for (int j = m; j >= x * cost[u]; j--)
                dp[i][j] = max(dp[i][j], dp[i][j - x * cost[u]] + x * val[u]);
        }
        // 不在 u 买，它的子树都不能买，直接跳过去
        for (int j = 0; j <= m; j++) dp[i][j] = max(dp[i][j], dp[last[i] + 1][j]);
    }
    ans = max(ans, dp[1][m]);
    del[c] = true;
    for (int v : g[c])  // 不在 c 买，那么买过的店，都在同一棵小树里
        if (!del[v]) solve(v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) g[i].clear(), del[i] = false;
        for (int i = 1; i <= n; i++) cin >> val[i];
        for (int i = 1; i <= n; i++) cin >> cost[i];
        for (int i = 1; i <= n; i++) cin >> num[i];
        for (int i = 1; i < n; i++) {
            int x, y;
            cin >> x >> y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        ans = 0;
        solve(1);
        cout << ans << "\n";
    }
    return 0;
}
