// n 个点，m 条边。同一块里的点，随便拿走一个，剩下的还是都连在一起，这样的一块叫点双连通分量。求出所有的点双连通分量
// 对应原库：class193/Code04_VBCC1.java、class193/Code04_VBCC2.java
// 测试链接：https://www.luogu.com.cn/problem/P8435
//
// 输入：第一行 n（最大 50 万）、m（最大 200 万）；后面 m 行，每行 u v，是一条边。
//       这些点不一定都连在一起，边可能重复，也可能自己连自己
// 输出：第一行，有几块；后面每行一块，先是有几个点，再是这些点。谁先谁后都行
//       一个点，不和别的点相连，自己算一块
// 样例输入：
// 7 8
// 1 3
// 2 4
// 3 5
// 2 5
// 6 4
// 2 5
// 6 3
// 2 7
// 样例输出：
// 3
// 2 2 7
// 5 3 6 4 2 5
// 2 1 3

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

int n, m;
vector<int> g[N];
int cur[N], dfn[N], low[N], tim;
int sta[N], top;  // 走到了，还没有分好块的点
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
        // 走完了，退一步。刚走完的叫 v，它上面的那个点叫 u
        int v = u;
        path.pop_back();
        if (path.empty()) break;
        u = path.back();
        low[u] = min(low[u], low[v]);
        if (low[v] >= dfn[u]) {  // v 和它下面的点，回不到 u 的上面。栈里从 v 往上，再加上 u，就是一块
            ans.push_back({u});  // u 放进来，可是不从栈里拿走：上面的那一块，还要用它
            int x;
            do {
                x = sta[top--];
                ans.back().push_back(x);
            } while (x != v);  // 弹到 v 为止，不是弹到 u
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
        if (u == v) continue;  // 自己连自己，没有用。不放进来，才看得出哪些点不和别的点相连
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int u = 1; u <= n; u++) {
        if (g[u].empty()) ans.push_back({u});  // 不和别的点相连，下面就没有 v，要自己放
        else if (!dfn[u]) tarjan(u);
    }
    cout << ans.size() << "\n";
    for (auto& block : ans) {
        cout << block.size();
        for (int x : block) cout << " " << x;
        cout << "\n";
    }
    return 0;
}
