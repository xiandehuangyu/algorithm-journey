// n 个路口，m 条单向的路。在路口 i 建检查站，要花 a[i]，能保护 i；从 i 能走到 j，还能走回来，也就能保护 j
// 要保护所有的路口，最少花多少？花得最少、建的个数也最少的办法，有几种？
// 对应原库：class189/Code08_Checkposts1.java、class189/Code08_Checkposts2.java
// 测试链接：https://www.luogu.com.cn/problem/CF427C
//
// 输入：第一行 n（最大 10 万）；第二行 n 个数 a[i]（0～10 亿）；第三行 m（最大 30 万）；
//       后面 m 行，每行 x y：一条从 x 到 y 的路
// 输出：一行两个数：最少花多少，有几种办法。种数对 1000000007 取余，花费不用取余
// 样例输入：
// 5
// 2 8 0 6 0
// 6
// 1 4
// 1 3
// 2 4
// 3 4
// 4 5
// 5 1
// 样例输出：
// 8 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, MOD = 1000000007;

int n, m, a[N];
vector<int> g[N];
int cur[N], dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
int mn[N], num[N];  // 每一块里：最便宜的是多少，有几个这么便宜的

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
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    cin >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    for (int i = 1; i <= n; i++) {
        int x = belong[i];
        if (!num[x] || a[i] < mn[x]) {  // 这一块的第一个，或者更便宜
            mn[x] = a[i];
            num[x] = 1;
        } else if (a[i] == mn[x]) {
            num[x]++;
        }
    }
    long long sum = 0, ways = 1;  // 10 万块，每块 10 亿，int 放不下
    for (int x = 1; x <= cnt; x++) {
        sum += mn[x];
        ways = ways * num[x] % MOD;  // 每块各挑各的，种数相乘
    }
    cout << sum << " " << ways << "\n";
    return 0;
}
