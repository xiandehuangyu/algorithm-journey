// 找出所有的强连通分量，和 01_scc_template.cpp 一样。点多了，递归可能崩溃，这里自己开一个栈
// 对应原库：class189/Code02_SCC1.java、class189/Code02_SCC2.java
// 测试链接：https://www.luogu.com.cn/problem/U224391
//
// 输入：第一行 n（最大 5 万）、m（最大 10 万）；后面 m 行，每行 u v：一条从 u 到 v 的边
// 输出：第一行有几块；后面每行一块，先是有几个点，再是这些点。块的顺序、块里的顺序，都随便
// 样例输入：
// 5 8
// 1 3
// 2 4
// 4 3
// 1 2
// 4 5
// 5 1
// 2 4
// 1 1
// 样例输出：
// 2
// 1 3
// 4 1 2 4 5

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;

int n, m;
vector<int> g[N];
int cur[N];  // 从 u 出去的边，已经看过几条了
int dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
vector<int> block[N];

void tarjan(int s) {
    vector<int> path = {s};  // 手里的路，从 s 走到 path.back()
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {  // 第一次来
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
        if (cur[u] < (int)g[u].size()) {  // 还有边没看
            int v = g[u][cur[u]++];
            if (!dfn[v]) path.push_back(v);  // 没走过，往下走
            else if (!belong[v]) low[u] = min(low[u], dfn[v]);
            continue;
        }
        if (dfn[u] == low[u]) {  // 边都看完了，看看是不是这一块里最早的
            cnt++;
            int v;
            do {
                v = sta[top--];
                belong[v] = cnt;
            } while (v != u);
        }
        path.pop_back();  // 退一步
        // 递归的时候，这一句写在 tarjan(v) 后面。这里要等 u 走完了，再告诉上一个点
        if (!path.empty()) low[path.back()] = min(low[path.back()], low[u]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    for (int i = 1; i <= n; i++) block[belong[i]].push_back(i);
    cout << cnt << "\n";
    for (int i = 1; i <= cnt; i++) {
        cout << block[i].size();
        for (int x : block[i]) cout << " " << x;
        cout << "\n";
    }
    return 0;
}
