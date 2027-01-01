// n 个软件，第 i 个占 W[i] 的空间，价值是 V[i]。第 i 个要先装了 D[i]，才能用，D[i] 是 0 就是不用靠别人
// 一共 m 的空间，能用的软件，价值加起来最多是多少？
// 对应原库：class190/Code07_SoftwareInstallation1.java、class190/Code07_SoftwareInstallation2.java
// 测试链接：https://www.luogu.com.cn/problem/P2515
//
// 输入：第一行 n（最大 100）、m（最大 500），都可以是 0；后面三行：n 个 W[i]（0～m）、n 个 V[i]（0～1000）、
//       n 个 D[i]（0～n，不会是 i 自己）
// 输出：价值最多是多少
// 样例输入：
// 3 10
// 5 5 6
// 2 3 4
// 0 1 1
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 105, M = 505;

int n, m, W[N], V[N], D[N];
vector<int> g[N];
int dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
int w[N], v[N], fa[N];  // 第 x 块：一共占多少，一共值多少，要先装哪一块（0 是不用靠别人）
int f[N][M];            // f[x][j]：第 x 块和靠它的那些，最多用 j 的空间，价值最多是多少

void tarjan(int u) {
    dfn[u] = low[u] = ++tim;
    sta[++top] = u;
    for (int to : g[u]) {
        if (!dfn[to]) {
            tarjan(to);
            low[u] = min(low[u], low[to]);
        } else if (!belong[to]) {
            low[u] = min(low[u], dfn[to]);
        }
    }
    if (dfn[u] == low[u]) {
        cnt++;
        int to;
        do {
            to = sta[top--];
            belong[to] = cnt;
        } while (to != u);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> W[i];
    for (int i = 1; i <= n; i++) cin >> V[i];
    for (int i = 1; i <= n; i++) {
        cin >> D[i];
        if (D[i]) g[D[i]].push_back(i);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    for (int i = 1; i <= n; i++) {
        int x = belong[i];
        w[x] += W[i];  // 绕成一圈的，要装就得一起装
        v[x] += V[i];
        if (D[i] && belong[D[i]] != x) fa[x] = belong[D[i]];
    }
    // 边是从 fa[x] 到 x 的，所以 x 的编号更小，先算
    for (int x = 1; x <= cnt; x++) {
        // 这时候 f[x] 里，靠 x 的那些已经都算进来了。再把 x 自己装上，装不下就什么也不装
        for (int j = m; j >= 0; j--) f[x][j] = j >= w[x] ? f[x][j - w[x]] + v[x] : 0;
        int p = fa[x];  // 交给它靠的那一块，给它 k 的空间
        for (int j = m; j >= 0; j--)
            for (int k = 0; k <= j; k++) f[p][j] = max(f[p][j], f[p][j - k] + f[x][k]);
    }
    cout << f[0][m] << "\n";
    return 0;
}
