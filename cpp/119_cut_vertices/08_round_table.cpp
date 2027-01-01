// n 个骑士，有的互相讨厌。开会的时候，坐成一圈，人数要是奇数，至少 3 个，互相讨厌的不能挨着坐。
// 有几个骑士，不管怎么安排，都参加不了会议
// 对应原库：class193/Code08_RoundTable1.java、class193/Code08_RoundTable2.java
// 测试链接：https://www.luogu.com.cn/problem/SP2878
//           https://www.spoj.com/problems/KNIGHTS/
//
// 输入：好几组。每组第一行 n（最大 1000）、m（最大 100 万）；后面 m 行，每行两个骑士，互相讨厌。读到 0 0 就结束
// 输出：每组一行，有几个骑士参加不了
// 样例输入：
// 5 5
// 1 4
// 1 5
// 2 5
// 3 4
// 4 5
// 0 0
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 1005;

int n, m;
bool hate[N][N];
vector<int> g[N];  // 不互相讨厌的，能挨着坐，连一条边
int dfn[N], low[N], tim, sta[N], top;
vector<vector<int>> blocks;
int color[N];  // 给点染两种颜色，0 和 1。往下走一步，就换一种
int id[N];     // 现在看的是第几块，就给这一块的点写上几
bool ok[N];    // 能参加会议

void tarjan(int u) {  // 点不多，用递归
    dfn[u] = low[u] = ++tim;
    sta[++top] = u;
    for (int v : g[u]) {
        if (!dfn[v]) {
            color[v] = 1 - color[u];
            tarjan(v);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) {
                blocks.push_back({u});
                int x;
                do {
                    x = sta[top--];
                    blocks.back().push_back(x);
                } while (x != v);
            }
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n >> m && (n || m)) {
        for (int u = 1; u <= n; u++) {
            g[u].clear();
            fill(hate[u] + 1, hate[u] + n + 1, false);
            dfn[u] = color[u] = id[u] = 0;
            ok[u] = false;
        }
        tim = top = 0;
        blocks.clear();
        for (int i = 1; i <= m; i++) {
            int a, b;
            cin >> a >> b;
            hate[a][b] = hate[b][a] = true;
        }
        for (int a = 1; a <= n; a++)
            for (int b = a + 1; b <= n; b++)
                if (!hate[a][b]) {
                    g[a].push_back(b);
                    g[b].push_back(a);
                }
        for (int u = 1; u <= n; u++)
            if (!dfn[u]) tarjan(u);

        for (int i = 0; i < (int)blocks.size(); i++) {
            for (int x : blocks[i]) id[x] = i + 1;
            bool odd = false;  // 这一块里，有没有奇数个点的圈
            for (int x : blocks[i])
                for (int y : g[x])
                    if (id[y] == i + 1 && color[x] == color[y]) odd = true;  // 两头颜色一样，就有
            if (odd)  // 有一个，这一块里的每个人，就都能找到一个
                for (int x : blocks[i]) ok[x] = true;
        }
        cout << count(ok + 1, ok + n + 1, false) << "\n";
    }
    return 0;
}
