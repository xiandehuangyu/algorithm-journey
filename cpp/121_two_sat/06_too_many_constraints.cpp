// 要写出 n 个数，每个都是 1～k，后面的不比前面的小。还有 m 条要求，一共三种：
// 1 i x：第 i 个数不能是 x；2 i j x：第 i 个加第 j 个，不超过 x；3 i j x：第 i 个加第 j 个，不少于 x
// 对应原库：class196/Code04_Constraints1.java、class196/Code04_Constraints2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1697F、https://codeforces.com/problemset/problem/1697/F
//
// 输入：第一行有几组（最多 1 万）；每组第一行 n、m、k（2～10），后面 m 行，每行一条要求。所有的 n、m 各自加起来，都不超过 2 万
// 输出：每组一行，打印这 n 个数，随便哪一种都行；做不到，打印 -1
// 样例输入：
// 4
// 4 0 4
// 2 2 3
// 3 1 2 3
// 1 2 2
// 3 3 2
// 1 1 1
// 2 2 3 2
// 3 2 3 2
// 5 5 5
// 3 2 5 7
// 2 4 5 10
// 3 4 5 6
// 3 3 4 7
// 2 1 5 7
// 样例输出：
// 1 4 4 4
// 1 3
// -1
// 1 4 4 4 4

#include <bits/stdc++.h>
using namespace std;

const int N = 20005 * 11 * 2;

int n, m, k;
vector<int> g[N];
int cur[N], dfn[N], low[N], tim, sta[N], top, belong[N], cnt;

// 第 i 个数到没到 v（1～k + 1）：到了，是点 at(i, v)；没到，是点 at(i, v) ^ 1。
// 算出来的 v 可能太小或者太大：比 1 小的，和 1 一样，一定到了；比 k + 1 大的，和 k + 1 一样，一定没到
int at(int i, int v) {
    v = max(1, min(k + 1, v));
    return ((i - 1) * (k + 1) + v - 1) * 2;
}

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
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> m >> k;
        int all = n * (k + 1) * 2;
        for (int u = 0; u < all; u++) {
            g[u].clear();
            cur[u] = dfn[u] = belong[u] = 0;
        }
        tim = cnt = 0;
        for (int i = 1; i <= n; i++) {
            add(at(i, 1) ^ 1, at(i, 1));                                     // 一定到了 1
            add(at(i, k + 1), at(i, k + 1) ^ 1);                             // 一定没到 k + 1
            for (int v = 1; v <= k; v++) add(at(i, v + 1), at(i, v));        // 到了 v + 1，就到了 v
            if (i < n)
                for (int v = 1; v <= k; v++) add(at(i, v), at(i + 1, v));    // 我到了 v，后面的也要到
        }
        while (m--) {
            int op, i, j, x;
            cin >> op >> i;
            if (op == 1) {
                cin >> x;
                add(at(i, x), at(i, x + 1));  // 不能是 x：到了 x，就一定到了 x + 1
            } else if (op == 2) {
                cin >> j >> x;  // 第 i 个至少是 v，第 j 个就最多是 x - v，到不了 x - v + 1
                for (int v = 1; v <= k; v++) add(at(i, v), at(j, x - v + 1) ^ 1);
            } else {
                cin >> j >> x;  // 第 i 个没到 v + 1，最多是 v，第 j 个就至少是 x - v
                for (int v = 1; v <= k; v++) add(at(i, v + 1) ^ 1, at(j, x - v));
            }
        }
        for (int u = 0; u < all; u++)
            if (!dfn[u]) tarjan(u);
        bool ok = true;
        for (int u = 0; u < all; u += 2)
            if (belong[u] == belong[u + 1]) ok = false;
        if (!ok) {
            cout << -1 << "\n";
            continue;
        }
        for (int i = 1; i <= n; i++) {
            int v = 1;
            while (belong[at(i, v + 1)] < belong[at(i, v + 1) ^ 1]) v++;  // 最多到几，就是几
            cout << v << " ";
        }
        cout << "\n";
    }
    return 0;
}
