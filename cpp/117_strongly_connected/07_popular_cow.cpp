// n 头牛，m 句话：a 喜欢 b。a 喜欢 b、b 喜欢 c，a 就也喜欢 c。每头牛都喜欢自己。有几头牛，被所有的牛喜欢？
// 对应原库：class189/Code04_PopularCow1.java、class189/Code04_PopularCow2.java
// 测试链接：https://www.luogu.com.cn/problem/P2341
//
// 输入：第一行 n（最大 1 万）、m（最大 5 万）；后面 m 行，每行 a b：a 喜欢 b
// 输出：被所有牛喜欢的，有几头
// 样例输入：
// 3 3
// 1 2
// 2 1
// 2 3
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 10005;

int n, m;
vector<int> g[N];
int dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
int out[N], siz[N];  // 每一块：有几条路走到别的块去，有几头牛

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
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    for (int u = 1; u <= n; u++) {
        siz[belong[u]]++;
        for (int v : g[u])
            if (belong[u] != belong[v]) out[belong[u]]++;
    }
    int ends = 0, ans = 0;  // ends：有几块走不出去
    for (int x = 1; x <= cnt; x++)
        if (!out[x]) {
            ends++;
            ans = siz[x];
        }
    // 走不出去的有两块，它们谁也不喜欢谁，就没有牛被所有牛喜欢
    cout << (ends == 1 ? ans : 0) << "\n";
    return 0;
}
