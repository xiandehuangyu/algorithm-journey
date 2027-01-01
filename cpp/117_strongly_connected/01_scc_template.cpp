// 一张图，n 个点，m 条边，边有方向。两个点互相都能走到，就分在同一块，这样的一块叫"强连通分量"。找出所有的块
// 对应原库：class189/Code01_SCC1.java、class189/Code01_SCC2.java
// 测试链接：https://www.luogu.com.cn/problem/B3609
//
// 输入：第一行 n（最大 1 万）、m（最大 10 万）；后面 m 行，每行 u v：一条从 u 到 v 的边。边可能重复，也可能 u = v
// 输出：第一行有几块；后面每行一块，从小到大。先打印 1 号点的那块，再打印 2 号点的，一直到 n 号点，打印过的跳过
// 样例输入：
// 6 8
// 1 2
// 1 5
// 2 6
// 5 6
// 6 1
// 5 3
// 6 4
// 3 4
// 样例输出：
// 3
// 1 2 5 6
// 3
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 10005;

int n, m;
vector<int> g[N];      // g[u]：从 u 出去，能走到哪些点
int dfn[N], tim;       // dfn[u]：u 是第几个走到的，0 是还没走到
int low[N];            // low[u]：从 u 和它下面的点，能回到的最早的点，是第几个走到的
int sta[N], top;       // 走到了，还没分好块的点
int belong[N], cnt;    // belong[u]：u 分在第几块，0 是还没分好
vector<int> block[N];  // 每一块里有哪些点

void tarjan(int u) {
    dfn[u] = low[u] = ++tim;
    sta[++top] = u;
    for (int v : g[u]) {
        if (!dfn[v]) {  // 没走过，往下走
            tarjan(v);
            low[u] = min(low[u], low[v]);  // 下面的点能回到哪里，u 也能
        } else if (!belong[v]) {           // 走过，还没分好：往回走了
            low[u] = min(low[u], dfn[v]);
        }
        // v 已经分好了，就不用管：要是它能走到 u，不会这么早就分好
    }
    if (dfn[u] == low[u]) {  // 回不到更早的点，u 就是这一块里最早的
        cnt++;
        int v;
        do {  // 栈里从 u 往上，都是这一块的
            v = sta[top--];
            belong[v] = cnt;
        } while (v != u);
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
    // 从一个点出发，不一定走得到所有的点，所以每个点都要看一遍
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    for (int i = 1; i <= n; i++) block[belong[i]].push_back(i);  // 从小到大放，不用再排序
    cout << cnt << "\n";
    for (int i = 1; i <= n; i++) {
        vector<int> &b = block[belong[i]];
        if (b[0] != i) continue;  // 不是这一块里最小的，前面已经打印过了
        for (int x : b) cout << x << " ";
        cout << "\n";
    }
    return 0;
}
