// n 个人里有一个杀手，每个人是杀手的可能都一样大。警察去问一个人：是平民，就说出认识的人里谁是杀手、谁是平民；
// 是杀手，警察就会被杀。警察挑最好的办法去问，不被杀、又找出杀手的概率，最大是多少？
// 对应原库：class190/Code09_KillingGame1.java、class190/Code09_KillingGame2.java
// 测试链接：https://www.luogu.com.cn/problem/P4819
//
// 输入：第一行 n（最大 10 万）、m（最大 30 万，可以是 0）；后面 m 行，每行 x y：x 认识 y
// 输出：最大的概率，保留 6 位小数
// 样例输入：
// 5 4
// 1 2
// 1 3
// 1 4
// 1 5
// 样例输出：
// 0.800000

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m;
vector<int> g[N], h[N];  // g 是原来的图，h 是缩成点以后的图
int cur[N], dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
int siz[N], in[N];  // in[y]：有几块能走进第 y 块，同一块来的只算一次
int seen[N];        // seen[y]：上一次数 in[y] 的时候，是从哪一块来的

void tarjan(int s) {
    vector<int> path = {s};  // 不用递归：可能是一条很长的链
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
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    for (int u = 1; u <= n; u++) {
        siz[belong[u]]++;
        for (int v : g[u])
            if (belong[u] != belong[v]) h[belong[u]].push_back(belong[v]);
    }
    for (int x = 1; x <= cnt; x++)
        for (int y : h[x])
            if (seen[y] != x) {  // x 到 y 可能有好几条边，只算一次
                seen[y] = x;
                in[y]++;
            }
    int ask = 0;        // 要冒险去问几个人
    bool skip = false;  // 有没有一个人，可以留到最后，不用问
    for (int x = 1; x <= cnt; x++) {
        if (in[x]) continue;
        ask++;  // 没有人认识这一块里的人，只好冒险问一个
        bool ok = siz[x] == 1;
        for (int y : h[x])
            if (in[y] == 1) ok = false;  // y 只能从 x 这里知道，不问 x 就不行
        if (ok) skip = true;
    }
    cout << fixed << setprecision(6) << 1 - (double)(ask - skip) / n << "\n";
    return 0;
}
