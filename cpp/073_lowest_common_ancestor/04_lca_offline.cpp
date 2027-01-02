// 最近公共祖先，写法 2：把所有的问题先读进来，走一遍树，一次答完（Tarjan 算法）。和 03_lca_doubling.cpp 是同一道题
// 对应原库：class118/Code03_Tarjan1.java、class118/Code03_Tarjan2.java
// 测试链接：https://www.luogu.com.cn/problem/P3379
//
// 输入：第一行 n、m（最大都是 500000）、root；下面 n - 1 行，每行两个点，中间有一条边；下面 m 行，每行 a b
// 输出：m 行
// 样例输入：
// 9 3 1
// 1 2
// 1 3
// 2 4
// 2 5
// 3 6
// 4 7
// 4 8
// 7 9
// 9 6
// 5 9
// 4 8
// 样例输出：
// 1
// 2
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;
vector<int> g[N];
vector<pair<int, int>> ask[N];  // ask[u]：和 u 有关的问题，{另一个点, 第几个问题}
int par[N];                     // 父亲
int fa[N];                      // 并查集。一棵子树走完了，就整个合并到上面的点，代表元素是最上面的那个
bool come[N];                   // 来过没有
int ans[N];

int find(int x) {
    // 一边走，一边让 x 改成指向"上一级的上一级"，路就短了一半。用循环，不怕链很长
    while (fa[x] != x) x = fa[x] = fa[fa[x]];
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, root;
    cin >> n >> m >> root;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    for (int i = 1; i <= m; i++) {
        int a, b;
        cin >> a >> b;
        // 先走到哪一个，现在还不知道，所以两边都记上
        ask[a].push_back({b, i});
        ask[b].push_back({a, i});
    }
    for (int i = 1; i <= n; i++) fa[i] = i;
    // 用栈代替递归。拿出来一个点，就把它的孩子都放进去，所以一棵子树没走完，不会去走别的
    vector<int> st = {root};
    int last = 0;  // 上一个走到的点
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        // 从上一个点往回退，退到 u 的父亲。退过的点，子树都走完了，合并到它的父亲
        while (last != par[u]) {
            fa[last] = par[last];
            last = par[last];
        }
        last = u;
        come[u] = true;
        // 另一个点来过了，它现在合并到了谁，答案就是谁。没来过的先不管，走到它的时候再答
        for (auto [v, id] : ask[u])
            if (come[v]) ans[id] = find(v);
        for (int v : g[u])
            if (v != par[u]) {
                par[v] = u;
                st.push_back(v);
            }
    }
    for (int i = 1; i <= m; i++) cout << ans[i] << "\n";
    return 0;
}
