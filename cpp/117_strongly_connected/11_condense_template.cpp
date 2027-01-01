// n 个点，m 条单向的边，每个点有一个数。随便从哪里出发，随便走，点和边都可以重复走，每个点的数只拿一次。最多拿多少？
// 对应原库：class190/Code01_CondenseTopo1.java、class190/Code01_CondenseTopo2.java
// 测试链接：https://www.luogu.com.cn/problem/P3387
//
// 输入：第一行 n（最大 1 万）、m（最大 10 万）；第二行 n 个数，每个点的数（0～1000）；后面 m 行，每行 u v：一条边
// 输出：最多拿多少
// 样例输入：
// 2 2
// 1 1
// 1 2
// 2 1
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 10005;

int n, m, a[N];
vector<int> g[N], h[N];  // g 是原来的图，h 是每一块缩成一个点以后的图
int dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
int sum[N];   // sum[x]：第 x 块里的数，加起来是多少
int best[N];  // best[x]：从第 x 块出发，最多拿多少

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
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    for (int u = 1; u <= n; u++) {
        sum[belong[u]] += a[u];  // 进了一块，里面的点都能走到，全拿走
        for (int v : g[u])
            if (belong[u] != belong[v]) h[belong[u]].push_back(belong[v]);
    }
    int ans = 0;
    // 从 x 能走到的块，都比 x 先分好，编号都比 x 小。所以从小到大算，要用的都已经算好了
    for (int x = 1; x <= cnt; x++) {
        for (int y : h[x]) best[x] = max(best[x], best[y]);
        best[x] += sum[x];
        ans = max(ans, best[x]);
    }
    cout << ans << "\n";
    return 0;
}
