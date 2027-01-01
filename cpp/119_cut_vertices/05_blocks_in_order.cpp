// n 个点，m 条边。求出所有的点双连通分量，这里叫"块"。每一块里的点，从小到大排；块和块之间，按字典序排
// 对应原库：class193/Code05_VBCC1.java、class193/Code05_VBCC2.java
// 测试链接：https://www.luogu.com.cn/problem/B3610
//
// 输入：第一行 n（最大 5 万）、m（最大 30 万）；后面 m 行，每行 u v，是一条边。
//       这些点不一定都连在一起，边可能重复，也可能自己连自己
// 输出：第一行，有几块；后面每行一块，是这一块里的点
//       一个点，不和别的点相连，不算一块
// 样例输入：
// 7 7
// 5 6
// 1 2
// 3 5
// 1 4
// 3 1
// 4 5
// 2 5
// 样例输出：
// 2
// 1 2 3 4 5
// 5 6

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;

int n, m;
vector<int> g[N];
int cur[N], dfn[N], low[N], tim, sta[N], top;
vector<vector<int>> ans;

void tarjan(int s) {
    vector<int> path = {s};
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
        if (cur[u] < (int)g[u].size()) {
            int v = g[u][cur[u]++];
            if (!dfn[v]) path.push_back(v);
            else low[u] = min(low[u], dfn[v]);
            continue;
        }
        int v = u;
        path.pop_back();
        if (path.empty()) break;
        u = path.back();
        low[u] = min(low[u], low[v]);
        if (low[v] >= dfn[u]) {
            ans.push_back({u});
            int x;
            do {
                x = sta[top--];
                ans.back().push_back(x);
            } while (x != v);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);  // 自己连自己的，放进来也不要紧：它走不到新的点，low 也不会变小
        g[v].push_back(u);
    }
    for (int u = 1; u <= n; u++)
        if (!dfn[u]) tarjan(u);  // 不和别的点相连的，下面没有 v，不会多出一块，正好不用管
    for (auto& block : ans) sort(block.begin(), block.end());
    sort(ans.begin(), ans.end());  // 两个 vector 比大小，本来就是按字典序比
    cout << ans.size() << "\n";
    for (auto& block : ans) {
        for (int x : block) cout << x << " ";
        cout << "\n";
    }
    return 0;
}
