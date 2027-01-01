// 有 p 个电台，第 i 个电台，发射功率在 l～r 里才能签。要定一个功率，是 1～M 里的整数，再选一些电台签下来。
// 有 n 条投诉，每条说两个电台，至少签一个；有 m 对电台会互相干扰，不能都签
// 对应原库：class196/Code08_RadioStations1.java、class196/Code08_RadioStations2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1215F、https://codeforces.com/problemset/problem/1215/F
//
// 输入：第一行 n p M m（都是 2～40 万）；后面 n 行，每行 x y：至少签一个；
//       后面 p 行，每行 l r；后面 m 行，每行 u v：不能都签
// 输出：做不到，打印 -1；做得到，第一行打印签了几个、功率是几，第二行打印签了谁，随便哪一种都行
// 样例输入：
// 2 4 4 2
// 1 3
// 2 3
// 1 4
// 1 2
// 3 4
// 1 4
// 1 2
// 3 4
// 样例输出：
// 2 3
// 1 3

#include <bits/stdc++.h>
using namespace std;

const int N = 400005;

int n, p, M, m;
vector<int> g[N * 4];  // 签第 i 个电台，是点 2i；不签，是点 2i + 1
int cur[N * 4], dfn[N * 4], low[N * 4], tim, sta[N * 4], top, belong[N * 4], cnt;

// 功率到没到 v，也是一样东西：到了，是点 at(v)；没到，是点 at(v) ^ 1
int at(int v) { return 2 * (p + v); }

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
    cin >> n >> p >> M >> m;
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        add(2 * x + 1, 2 * y);  // 不签 x，就要签 y
    }
    for (int i = 1; i <= p; i++) {
        int l, r;
        cin >> l >> r;
        add(2 * i, at(l));          // 签了 i，功率就要到 l
        add(2 * i, at(r + 1) ^ 1);  // 还不能到 r + 1
    }
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        add(2 * u, 2 * v + 1);  // 签了 u，就不能签 v
    }
    for (int v = 1; v <= M; v++) add(at(v + 1), at(v));  // 到了 v + 1，就一定到了 v
    add(at(1) ^ 1, at(1));                               // 一定到了 1：让"没到 1"变成矛盾
    add(at(M + 1), at(M + 1) ^ 1);                       // 一定没到 M + 1
    for (int u = 2; u <= at(M + 1) + 1; u++)
        if (!dfn[u]) tarjan(u);
    for (int u = 2; u <= at(M + 1); u += 2)
        if (belong[u] == belong[u + 1]) {
            cout << -1 << "\n";
            return 0;
        }
    vector<int> ans;
    for (int i = 1; i <= p; i++)
        if (belong[2 * i] < belong[2 * i + 1]) ans.push_back(i);
    int f = 0;
    while (belong[at(f + 1)] < belong[at(f + 1) ^ 1]) f++;  // 最多到几，功率就是几
    cout << ans.size() << " " << f << "\n";
    for (int i : ans) cout << i << " ";
    cout << "\n";
    return 0;
}
