// 有 n 个数，每个不是 0 就是 1。有 m 条要求，每条是：第 i 个数是 a，或者第 j 个数是 b，至少有一边要成立。
// 给每个数选 0 或者 1，让所有的要求都成立
// 对应原库：class196/Code01_2SAT1.java、class196/Code01_2SAT2.java
// 测试链接：https://www.luogu.com.cn/problem/P4782
//
// 输入：第一行 n、m（最大 100 万）；后面 m 行，每行 i a j b
// 输出：做不到，打印 IMPOSSIBLE；做得到，第一行打印 POSSIBLE，第二行打印每个数选了几，随便哪一种都行
// 样例输入：
// 3 1
// 1 1 3 0
// 样例输出：
// POSSIBLE
// 0 0 0

#include <bits/stdc++.h>
using namespace std;

const int N = 2000005;

int n, m;
vector<int> g[N];  // 第 i 个数选 0，是点 2i；选 1，是点 2i + 1。所以一个点是 x，它的反面就是 x ^ 1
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
        int i, a, j, b;
        cin >> i >> a >> j >> b;
        add(2 * i + (a ^ 1), 2 * j + b);  // 第 i 个数不是 a，第 j 个数就一定要是 b
    }
    for (int u = 2; u <= 2 * n + 1; u++)
        if (!dfn[u]) tarjan(u);
    for (int i = 1; i <= n; i++)
        if (belong[2 * i] == belong[2 * i + 1]) {  // 选 0 就要选 1，选 1 就要选 0，怎么选都不对
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    cout << "POSSIBLE\n";
    for (int i = 1; i <= n; i++) cout << (belong[2 * i + 1] < belong[2 * i]) << " ";  // 谁先分好，就选谁
    cout << "\n";
    return 0;
}
