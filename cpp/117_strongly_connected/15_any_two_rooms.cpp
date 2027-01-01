// n 个房间，m 条单向的走廊。是不是随便挑两个房间，都能从其中一个走到另一个（只要有一边能走到就行）？
// 对应原库：class189/Code09_HasPath1.java、class189/Code09_HasPath2.java
// 测试链接：https://www.luogu.com.cn/problem/P10944
//
// 输入：第一行 T（最多 3）组数据；每组第一行 n（最大 1000）、m（最大 5999）；
//       后面 m 行，每行 u v：一条从 u 到 v 的走廊
// 输出：每组打印一行，Yes 或者 No
// 样例输入：
// 1
// 3 3
// 1 2
// 2 3
// 3 1
// 样例输出：
// Yes

#include <bits/stdc++.h>
using namespace std;

const int N = 1005;

int T, n, m;
vector<int> g[N];
int dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
bool linked[N];  // linked[x]：有没有一条边，从第 x + 1 块走到第 x 块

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
    cin >> T;
    while (T--) {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) {  // 上一组留下来的，都要清掉
            g[i].clear();
            dfn[i] = belong[i] = 0;
            linked[i] = false;
        }
        tim = cnt = 0;  // top 不用清：每个点都分好了，栈一定是空的
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
        }
        for (int i = 1; i <= n; i++)
            if (!dfn[i]) tarjan(i);
        for (int u = 1; u <= n; u++)
            for (int v : g[u])
                if (belong[u] == belong[v] + 1) linked[belong[v]] = true;
        bool yes = true;
        // 每条边都从大编号走到小编号。从 x + 1 走到 x，中间插不进别的编号，只能是直接的一条边
        for (int x = 1; x < cnt; x++) yes = yes && linked[x];
        cout << (yes ? "Yes" : "No") << "\n";
    }
    return 0;
}
