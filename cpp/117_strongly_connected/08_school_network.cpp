// n 所学校，一些单向的线路，软件沿着线路传。问：
// 1) 至少把软件交给几所学校，所有的学校才都能拿到？
// 2) 至少再加几条线路，随便交给哪一所学校，所有的学校都能拿到？
// 对应原库：class189/Code06_NetworkOfSchools1.java、class189/Code06_NetworkOfSchools2.java
// 测试链接：https://www.luogu.com.cn/problem/P2812
//
// 输入：第一行 n（最大 1 万）；后面 n 行，第 i 行是 i 号学校能直接传给哪些学校，最后用 0 结尾。线路一共最多 5 万条
// 输出：两行，两个问题的答案
// 样例输入：
// 5
// 2 0
// 4 0
// 5 0
// 1 0
// 0
// 样例输出：
// 2
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 10005;

int n;
vector<int> g[N];
int dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
int in[N], out[N];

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
    cin >> n;
    for (int u = 1; u <= n; u++) {
        int v;
        while (cin >> v && v) g[u].push_back(v);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    for (int u = 1; u <= n; u++)
        for (int v : g[u])
            if (belong[u] != belong[v]) {
                out[belong[u]]++;
                in[belong[v]]++;
            }
    int heads = 0, tails = 0;  // heads：没有人能传给它的块。tails：传不出去的块
    for (int x = 1; x <= cnt; x++) {
        heads += !in[x];
        tails += !out[x];
    }
    cout << heads << "\n";
    // 一条新线路，最多解决一个 heads 和一个 tails。已经是一整块了，就一条也不用加
    cout << (cnt == 1 ? 0 : max(heads, tails)) << "\n";
    return 0;
}
