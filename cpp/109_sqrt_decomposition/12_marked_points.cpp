// 一棵树，每个点上有一个数。m 次问：给几条路，这些路经过的点上，一共有几种不同的数？最小的、没有出现的数是几？
// 做法二：随便挑一些点做记号，两个记号之间，当成一块
// 对应原库：class173/Code06_Random1.java、class173/Code06_Random2.java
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

const int N = 100005, B = 1000, H = 17, V = 30001;

int n, m, f;
int a[N];
vector<int> g[N];
int dep[N], to[H][N];    // to[p][u]：从 u 往上跳 2 的 p 次方步，到谁。to[0][u] 就是父亲
int id[N];               // u 是第几个有记号的点。0 就是没有记号
int up[N];               // u 有记号的话，往上走，下一个有记号的点是谁。没有就是 0
bitset<V> b[N / B + 2];  // 第 k 个有记号的点，从它往上，到 up 之前（不算 up），有哪些数
bitset<V> ans;

void prepare() {
    vector<int> q = {1};
    dep[1] = 1;
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (int v : g[u])
            if (v != to[0][u]) to[0][v] = u, dep[v] = dep[u] + 1, q.push_back(v);
    }
    for (int p = 1; p < H; p++)
        for (int u = 1; u <= n; u++) to[p][u] = to[p - 1][to[p - 1][u]];
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    int cnt = 0;
    vector<int> marked;
    while (cnt < n / B + 1) {  // 一共 n 个点，挑 n / B 个左右，平均走 B 步就能碰到一个
        int u = rng() % n + 1;
        if (id[u]) continue;
        id[u] = ++cnt;
        marked.push_back(u);
    }
    for (int u : marked) {
        int x = u;
        do {
            b[id[u]][a[x]] = 1;
            x = to[0][x];
        } while (x && !id[x]);
        up[u] = x;
    }
}

int lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int p = H - 1; p >= 0; p--)
        if (dep[to[p][x]] >= dep[y]) x = to[p][x];
    if (x == y) return x;
    for (int p = H - 1; p >= 0; p--)
        if (to[p][x] != to[p][y]) x = to[p][x], y = to[p][y];
    return to[0][x];
}

// 从 x 往上走到 p（不算 p），经过的数都放进答案。p 是 x 的祖先
void walk(int x, int p) {
    while (x != p && !id[x]) ans[a[x]] = 1, x = to[0][x];     // 先一步一步，走到一个有记号的
    while (dep[up[x]] >= dep[p]) ans |= b[id[x]], x = up[x];  // 一段一段地跳，不能跳过了头
    while (x != p) ans[a[x]] = 1, x = to[0][x];               // 剩下的，再一步一步走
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
            int p = lca(x, y);
            walk(x, p);
            walk(y, p);
            ans[a[p]] = 1;
        }
        int kinds = ans.count(), mex = (~ans)._Find_first();
        cout << kinds << " " << mex << "\n";
        last = kinds + mex;
    }
    return 0;
}
