// n 个村庄，m 条路，有的单向，有的双向。找一个最大的强连通分量。一样大的，要字典序最小的
// 对应原库：class189/Code03_SCC1.java、class189/Code03_SCC2.java
// 测试链接：https://www.luogu.com.cn/problem/P1726
//
// 输入：第一行 n（最大 5000）、m（最大 5 万，可以是 0）；后面 m 行，每行 a b t：
//       t 是 1，路从 a 到 b；t 是 2，两边都能走
// 输出：第一行最大的块有几个村庄；第二行从小到大，是哪些村庄
// 样例输入：
// 5 5
// 1 2 1
// 1 3 2
// 2 4 2
// 5 1 2
// 3 5 1
// 样例输出：
// 3
// 1 3 5

#include <bits/stdc++.h>
using namespace std;

const int N = 5005;

int n, m;
vector<int> g[N];
int dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
int siz[N];  // siz[x]：第 x 块有几个点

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
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int a, b, t;
        cin >> a >> b >> t;
        g[a].push_back(b);
        if (t == 2) g[b].push_back(a);  // 双向的路，就是两条单向的
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    for (int i = 1; i <= n; i++) siz[belong[i]]++;
    int best = *max_element(siz + 1, siz + cnt + 1);
    // 两块没有相同的点，比字典序，就是比最小的那个点。所以从 1 往后找，先碰到谁就是谁
    int i = 1;
    while (siz[belong[i]] != best) i++;
    cout << best << "\n";
    for (int j = i; j <= n; j++)
        if (belong[j] == belong[i]) cout << j << " ";
    cout << "\n";
    return 0;
}
