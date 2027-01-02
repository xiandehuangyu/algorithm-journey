// 一张图，n 个点。仙人掌：随便两个点都能互相走到，每条边最多在一个环上。
// 要是仙人掌，问去掉几条边以后还都连着的，有几种去法，一条也不去也算一种。要不是仙人掌，打印 0
// 对应原库：class200/Code01_CactusDeleteEdge1.java、class200/Code01_CactusDeleteEdge2.java
// 对应原库：class200/ShowDetail1.java、class200/ShowDetail2.java
// 测试链接：https://www.luogu.com.cn/problem/P4129
//
// 输入：第一行 n（最大 2 万）、m；后面 m 行，每行先是 k，再是 k 个点，挨着的两个点之间有一条边。每条边只会出现一次
// 输出：有几种去法。这个数可能有几千位
// 样例输入：
// 14 3
// 9 1 2 3 4 5 6 7 8 3
// 7 2 9 10 11 12 13 10
// 2 2 14
// 样例输出：
// 35

#include <bits/stdc++.h>
using namespace std;

const int N = 20005, BASE = 100000000;

int n, m;
vector<int> g[N];
int fa[N], dfn[N], cur[N], tim;  // 父亲、第几个走到、看到第几个邻居了
bool on[N];                      // x 和 fa[x] 之间的边，是不是已经在一个环上了
vector<int> len;                 // 每个环有几条边

// 从 1 出发，深搜一遍，把环都找出来。不是仙人掌，就返回 false
bool find_rings() {
    vector<int> path = {1};  // 从 1 走到现在这个点，路上有谁。自己开一个栈，点再多也不怕
    dfn[1] = ++tim;
    while (!path.empty()) {
        int u = path.back();
        if (cur[u] == (int)g[u].size()) {  // 邻居都看过了，退回去
            path.pop_back();
            continue;
        }
        int v = g[u][cur[u]++];
        if (!dfn[v]) {  // 没走过，往下走
            fa[v] = u;
            dfn[v] = ++tim;
            path.push_back(v);
        } else if (v != fa[u] && dfn[v] < dfn[u]) {  // v 在 u 的上面：从 u 爬到 v，再加上这条边，就是一个环
            int edges = 1;
            for (int x = u; x != v; x = fa[x]) {
                if (on[x]) return false;  // 爬过的边，又爬了一次，它就在两个环上了
                on[x] = true;
                edges++;
            }
            len.push_back(edges);
        }
    }
    return tim == n;  // 有的点走不到，也不行
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    while (m--) {
        int k, x, y;
        cin >> k >> x;
        while (--k) {
            cin >> y;
            g[x].push_back(y);
            g[y].push_back(x);
            x = y;
        }
    }
    if (!find_rings()) {
        cout << "0\n";
        return 0;
    }
    // 一个环上，最多去掉 1 条边，所以有 len + 1 种。环和环没有关系，全都乘起来。不在环上的边，一条也不能去掉
    vector<int> ans = {1};  // 一格放 8 位，低的在前面
    for (int x : len) {
        long long carry = 0;
        for (int &d : ans) {
            carry += (long long)d * (x + 1);
            d = carry % BASE;
            carry /= BASE;
        }
        if (carry) ans.push_back(carry);
    }
    cout << ans.back();
    // 后面的格子，不够 8 位要补 0
    for (int i = (int)ans.size() - 2; i >= 0; i--) cout << setw(8) << setfill('0') << ans[i];
    cout << "\n";
    return 0;
}
