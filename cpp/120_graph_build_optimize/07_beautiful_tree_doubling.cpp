// 和 06_beautiful_tree_chains.cpp 是同一道题：把 1～n 填到树的点上，要求一条路上，c 上的数最小，或者最大。
// 写法 2：倍增。每个点往上数 2 个、4 个、8 个……各有一个格子，不用切链，也不用线段树
// 对应原库：class195/Code07_BeautifulTreeST1.java、class195/Code07_BeautifulTreeST2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1904F
//
// 输入：第一行 n、m（最大都是 20 万）；后面 n - 1 行，每行两个点，之间有一条边；再 m 行，每行一条要求，c 一定在路上
// 输出：n 个数，是 1 号、2 号……n 号点上填的。填不出来，打印 -1。有很多种填法，打印哪一种都可以
// 样例输入：
// 7 5
// 1 2
// 1 3
// 1 4
// 3 5
// 4 6
// 3 7
// 1 6 5 1
// 2 6 7 3
// 1 2 7 1
// 1 7 5 7
// 2 4 2 2
// 样例输出：
// 1 6 7 3 5 4 2

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, H = 18;  // 最深 20 万层，比 2 的 18 次方小
const int T = N * 35;          // 每个点往上，最多 17 种长度，出、入各一个格子，再加上自己
const int E = N * 120;         // 每个格子 2 条边；每条要求，最多拆成 48 格

int n, m;
vector<int> tr[N];
int dep[N], to[N][H];              // to[u][p]：从 u 往上跳 2 的 p 次方步，到谁
int outId[N][H], inId[N][H], tot;  // 从 u 开始，往上数 2 的 p 次方个点，是哪个格子

// 格子有 700 万个，每个都开一个 vector 太占内存，用第 41 章的链式前向星
int head[T], nxt[E], ver[E], cnt, deg[T];
int q[T], ans[N];

void add(int u, int v) {  // u 要比 v 小
    ver[++cnt] = v;
    nxt[cnt] = head[u];
    head[u] = cnt;
    deg[v]++;
}

// 从上往下走，走到 u 的时候，上面的格子都建好了
void build() {
    vector<int> order = {1};
    dep[1] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        outId[u][0] = inId[u][0] = u;             // 只有 1 个点，就是 u 自己
        for (int p = 1; 1 << p <= dep[u]; p++) {  // 从 u 往上数，不够 2 的 p 次方个，就不建
            int v = to[u][p - 1];  // 一格分成两半：下面一半从 u 开始，上面一半从 v 开始
            to[u][p] = to[v][p - 1];
            outId[u][p] = ++tot;  // 出：小的往大的走
            add(outId[u][p - 1], tot);
            add(outId[v][p - 1], tot);
            inId[u][p] = ++tot;  // 入：大的往小的走
            add(tot, inId[u][p - 1]);
            add(tot, inId[v][p - 1]);
        }
        for (int v : tr[u])
            if (v != to[u][0]) {
                to[v][0] = u;
                dep[v] = dep[u] + 1;
                order.push_back(v);
            }
    }
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int p = 0; p < H; p++)
        if (d >> p & 1) a = to[a][p];
    if (a == b) return a;
    for (int p = H - 1; p >= 0; p--)
        if (to[a][p] != to[b][p]) {
            a = to[a][p];
            b = to[b][p];
        }
    return to[a][0];
}

// 从 u 开始，往上数 len 个点，都和 c 比大小。把 len 拆成二进制，一格一格往上接
void link(int op, int u, int len, int c) {
    for (int p = 0; p < H; p++)
        if (len >> p & 1) {
            if (op == 1) add(c, inId[u][p]);  // c 最小
            else add(outId[u][p], c);         // c 最大
            u = to[u][p];
        }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        tr[u].push_back(v);
        tr[v].push_back(u);
    }
    tot = n;
    build();
    while (m--) {
        int op, a, b, c;
        cin >> op >> a >> b >> c;
        int l = lca(a, b);
        if (lca(a, c) != c) swap(a, b);  // 让 c 在 a 往上走的那一边
        // 去掉 c，路就剩下三段：a 到 c 的下面，c 的上面到 l，b 到 l 的下面。没有的那一段，长度正好是 0
        link(op, a, dep[a] - dep[c], c);
        link(op, to[c][0], dep[c] - dep[l], c);
        link(op, b, dep[b] - dep[l], c);
    }
    int l = 0, r = 0, now = 0;
    for (int i = 1; i <= tot; i++)
        if (deg[i] == 0) q[r++] = i;
    while (l < r) {
        int u = q[l++];
        if (u <= n) ans[u] = ++now;
        for (int e = head[u]; e; e = nxt[e])
            if (--deg[ver[e]] == 0) q[r++] = ver[e];
    }
    if (r < tot) {
        cout << "-1\n";
        return 0;
    }
    for (int i = 1; i <= n; i++) cout << ans[i] << " ";
    cout << "\n";
    return 0;
}
