// n 个点，m 条边，点分成 k 个部分。每个部分要正好选一个点；每条边的两头，至少要有一个被选。能不能做到
// 对应原库：class196/Code06_Riddle1.java、class196/Code06_Riddle2.java
// 测试链接：https://www.luogu.com.cn/problem/P6378
//
// 输入：第一行 n、m、k（都最大 100 万）；后面 m 行，每行 a b：一条边；后面 k 行，每行先是 w，再是这个部分里的 w 个点
// 输出：能，打印 TAK；不能，打印 NIE
// 样例输入：
// 6 5 2
// 1 2
// 3 1
// 1 4
// 5 2
// 6 2
// 3 3 4 2
// 3 1 6 5
// 样例输出：
// TAK

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;

int n, m, k;
vector<int> g[N * 4];  // 选第 i 个点，是点 2i；不选，是点 2i + 1
int cur[N * 4], dfn[N * 4], low[N * 4], tim, sta[N * 4], top, belong[N * 4], cnt;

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
    cin >> n >> m >> k;
    while (m--) {
        int a, b;
        cin >> a >> b;
        add(2 * a + 1, 2 * b);  // 不选 a，就要选 b
    }
    // 一个部分里的点，排成一行，从头往后看。每个点再配一格：看到这里，选过没有。
    // 第 x 个点的格子，选过，是点 2(n + x)；没选过，是点 2(n + x) + 1
    while (k--) {
        int w, last = 0;
        cin >> w;
        while (w--) {
            int x;
            cin >> x;
            add(2 * x, 2 * (n + x));  // 选了 x，看到这里就选过了
            if (last) {
                add(2 * (n + last), 2 * (n + x));  // 看到上一个就选过了，看到这里也是选过
                add(2 * (n + last), 2 * x + 1);    // 看到上一个就选过了，就不能再选 x
            }
            last = x;
        }
    }
    for (int u = 2; u <= 4 * n + 1; u++)
        if (!dfn[u]) tarjan(u);
    bool ok = true;
    for (int u = 2; u <= 4 * n + 1; u += 2)
        if (belong[u] == belong[u + 1]) ok = false;
    cout << (ok ? "TAK" : "NIE") << "\n";
    return 0;
}
