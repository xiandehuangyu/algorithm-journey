// 有 n 个党，每个党有两个代表，第 i 个党的代表是 2i - 1 号和 2i 号。有 m 对代表互相讨厌，不能都选。
// 每个党正好选一个代表，能不能做到
// 对应原库：class196/Code02_Committee1.java、class196/Code02_Committee2.java
// 测试链接：https://www.luogu.com.cn/problem/P5782
//
// 输入：第一行 n（最大 8000）、m（最大 2 万）；后面 m 行，每行 a b：这两个代表互相讨厌
// 输出：做不到，打印 NIE；做得到，从小到大打印选了谁，一行一个，随便哪一种都行
// 样例输入：
// 3 2
// 1 3
// 2 4
// 样例输出：
// 1
// 4
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 16005;

int n, m;
vector<int> g[N];  // 代表的编号都减 1，同一个党的两个，就正好是 2i 和 2i + 1，互相是反面
int cur[N], dfn[N], low[N], tim, sta[N], top, belong[N], cnt;

// 选了 a，就一定要选 b。反过来，没选 b，就一定没选 a。这两条边，总是一起加
void add(int a, int b) {
    g[a].push_back(b);
    g[b ^ 1].push_back(a ^ 1);
}

// 和第 117 章一样，求强连通分量，自己开一个栈。走得到的先分好，belong 小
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
    cin >> n >> m;
    while (m--) {
        int a, b;
        cin >> a >> b;
        a--, b--;
        add(a, b ^ 1);  // 选了 a，就不能选 b，那个党只能选另一个
    }
    for (int u = 0; u < 2 * n; u++)
        if (!dfn[u]) tarjan(u);
    for (int u = 0; u < 2 * n; u += 2)
        if (belong[u] == belong[u ^ 1]) {
            cout << "NIE\n";
            return 0;
        }
    for (int u = 0; u < 2 * n; u++)
        if (belong[u] < belong[u ^ 1]) cout << u + 1 << "\n";
    return 0;
}
