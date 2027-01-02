// 有 n 个休息点、m 条边，连成一棵一棵的树。有 q 次操作：
// 1 x：x 在的那棵树，最远的两个点隔着几条边？
// 2 x y：x 和 y 不在同一棵树的话，在两棵树里各选一个点，连一条边，让新的树里最远的两个点尽量近
// 对应原库：class121/Code03_BuildPark.java
// 测试链接：https://www.luogu.com.cn/problem/P2195
//
// 输入：第一行 n m q（n、q 最大 300000）；下面 m 行，每行一条边；下面 q 行，每行一次操作
// 输出：每次操作 1，输出一行
// 样例输入：
// 7 5 4
// 1 2
// 2 3
// 3 4
// 5 6
// 6 7
// 1 1
// 1 5
// 2 1 7
// 1 6
// 样例输出：
// 3
// 2
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 300005;
vector<int> g[N];
int fa[N];  // 并查集，第 39 章
int d[N];   // d[x]：x 是代表的话，这棵树的直径
int par[N], down[N];

int find(int x) {
    while (fa[x] != x) x = fa[x] = fa[fa[x]];  // 不用递归。合并的时候没有看谁大谁小，一堆可能连成很长的链，递归太深会崩溃
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    while (m--) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int s = 1; s <= n; s++) {
        if (fa[s]) continue;
        // s 还没有来过，就拿它当根，走遍这棵树。s 就是代表
        vector<int> t = {s};
        fa[s] = s;
        for (int i = 0; i < (int)t.size(); i++) {
            int u = t[i];
            for (int v : g[u])
                if (v != par[u]) {
                    par[v] = u;
                    fa[v] = s;
                    t.push_back(v);
                }
        }
        for (int i = (int)t.size() - 1; i > 0; i--) {
            int v = t[i], u = par[v];
            d[s] = max(d[s], down[u] + down[v] + 1);
            down[u] = max(down[u], down[v] + 1);
        }
    }
    while (q--) {
        int op, x, y;
        cin >> op >> x;
        x = find(x);
        if (op == 1) {
            cout << d[x] << "\n";
            continue;
        }
        cin >> y;
        y = find(y);
        if (x == y) continue;
        fa[y] = x;
        // 连两条直径的正中间。走过新的边，最远是一半 + 1 + 一半；不走新的边，就是原来的两条直径
        d[x] = max({d[x], d[y], (d[x] + 1) / 2 + 1 + (d[y] + 1) / 2});
    }
    return 0;
}
