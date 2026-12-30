// 一棵树，每个点上有一个数。m 次问：给几条路，这些路经过的点上，一共有几种不同的数？最小的、没有出现的数是几？
// 做法一：把树剖成链，排成一排，再分块
// 对应原库：class173/Code05_HLD1.java、class173/Code05_HLD2.java
// 测试链接：https://www.luogu.com.cn/problem/P3603
//
// 输入：第一行 n、m、f；第二行 n 个数，每个点上的数（0 到 30000）；后面 n - 1 行，每行一条边；
//       后面 m 行，每行先是 k，这一问有几条路，再是 k 对点。n 最大 10^5，所有的 k 加起来最大 10^5。
//       f 是 1 的话，每个点的编号，都要先异或上一问两个答案的和（第一问的时候是 0），才是真正的点
// 输出：每问一行，两个数：有几种，最小的没有出现的数（从 0 开始）
// 样例输入：
// 10 1 0
// 0 0 0 1 1 0 2 2 1 2
// 2 3
// 1 2
// 4 5
// 3 4
// 7 8
// 6 7
// 5 6
// 9 10
// 8 9
// 1
// 6 8
// 样例输出：
// 2 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, B = 3000, V = 30001;

int n, m, f;
int a[N];
vector<int> g[N];
int fa[N], dep[N], sz[N];
int son[N];              // 子树最大的那个孩子
int top[N];              // 这条链最上面的点
int dfn[N], val[N];      // dfn[u]：u 排在第几个，从 0 开始；val[i]：排第 i 个的点上，是什么数
bitset<V> b[N / B + 1];  // 每一块里有哪些数，出现了的是 1
bitset<V> ans;

void prepare() {
    vector<int> order = {1};
    dep[1] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : g[u])
            if (v != fa[u]) fa[v] = u, dep[v] = dep[u] + 1, order.push_back(v);
    }
    for (int i = n - 1; i > 0; i--) {
        int u = order[i], p = fa[u];
        sz[u]++;
        sz[p] += sz[u];
        if (sz[u] > sz[son[p]]) son[p] = u;
    }
    int cnt = 0;
    for (int u : order)
        if (u != son[fa[u]])  // u 是一条链最上面的点，从它往下，整条链一个挨一个地排
            for (int v = u; v; v = son[v]) {
                top[v] = u;
                b[cnt / B][a[v]] = 1;
                val[cnt] = a[v];
                dfn[v] = cnt++;
            }
}

// 排在第 l 个到第 r 个的点，上面的数都放进答案
void walk(int l, int r) {
    for (int i = l; i <= r;)
        if (i % B == 0 && i + B - 1 <= r) {
            ans |= b[i / B];
            i += B;
        } else {
            ans[val[i]] = 1;
            i++;
        }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> f;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    prepare();
    int last = 0;
    while (m--) {
        int k, x, y;
        cin >> k;
        ans.reset();
        while (k--) {
            cin >> x >> y;
            if (f) x ^= last, y ^= last;
            while (top[x] != top[y]) {  // 不在一条链上，链顶深的那个先跳
                if (dep[top[x]] < dep[top[y]]) swap(x, y);
                walk(dfn[top[x]], dfn[x]);
                x = fa[top[x]];
            }
            walk(min(dfn[x], dfn[y]), max(dfn[x], dfn[y]));
        }
        int kinds = ans.count(), mex = (~ans)._Find_first();  // 取反以后，第一个 1，就是没有出现的
        cout << kinds << " " << mex << "\n";
        last = kinds + mex;
    }
    return 0;
}
