// 一棵有 n 个点的树，每个点上的数一开始是 0，走一条边算 1 步。m 次操作：
// M x k v：离 x 不超过 k 步的点，都加上 v。
// Q x：x 上的数现在是多少？
// 对应原库：class185/Code02_Game1.java、class185/Code02_Game2.java
// 测试链接：https://www.luogu.com.cn/problem/P10603
//
// 输入：第一行 n m（最大都是 10 万）；后面 n - 1 行，每行一条边；再 m 行，每行一个操作（v 在 -10000 到 10000 之间）
// 输出：每次问一行
// 样例输入：
// 7 6
// 1 2
// 1 4
// 1 5
// 2 3
// 2 7
// 5 6
// M 1 1 2
// Q 5
// M 2 2 3
// Q 3
// M 1 2 1
// Q 2
// 样例输出：
// 2
// 3
// 6

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, LOG = 18;

struct Bit {  // 和上一题的方向反过来：写在第 i 格，问的是从第 i 格到最后
    vector<int> t;

    void add(int i, int x) {  // 比最远的还远，就写在最后一格
        for (i = min(i + 1, (int)t.size() - 1); i > 0; i -= i & -i) t[i] += x;
    }

    int sum(int i) {
        int res = 0;
        for (i++; i < (int)t.size(); i += i & -i) res += t[i];
        return res;
    }
};

int n, m;
int siz[N], fa[N], q[N];
bool del[N];
vector<int> g[N];
int up[N], lev[N], dis[LOG][N];
Bit all[N];   // c 这一块里的点，离 c 不超过几步的，都加上几
Bit part[N];  // 也是 c 这一块里的点，离 up[c] 不超过几步的，多加了几

int walk(int s, int k) {
    int len = 0;
    q[len++] = s, fa[s] = 0, dis[k][s] = 0;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (int v : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dis[k][v] = dis[k][u] + 1;
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s, int k) {
    int len = walk(s, k);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

void build(int s, int p, int k) {
    int c = centroid(s, k);
    up[c] = p, lev[c] = k;
    int len = walk(c, k);
    all[c].t.resize(len + 1);
    part[c].t.resize(len + 2);
    del[c] = true;
    for (int v : g[c])
        if (!del[v]) build(v, c, k + 1);
}

void change(int x, int k, int v) {
    for (int c = x, son = 0; c; son = c, c = up[c]) {
        int e = k - dis[lev[c]][x];  // 从 x 走到 c，还能再走 e 步
        if (e < 0) continue;
        all[c].add(e, v);              // c 这一块里，离 c 不超过 e 步的，都加上 v
        if (son) part[son].add(e, v);  // 和 x 在同一边的，在下面一层加过了。先记下来，问的时候减掉
    }
}

int ask(int x) {
    int res = 0;
    for (int c = x, son = 0; c; son = c, c = up[c]) {
        int e = dis[lev[c]][x];  // 写在 e 格和后面的，都加到过 x
        res += all[c].sum(e);
        if (son) res -= part[son].sum(e);
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    build(1, 0, 1);
    while (m--) {
        char op;
        int x, k, v;
        cin >> op >> x;
        if (op == 'M') {
            cin >> k >> v;
            change(x, k, v);
        } else {
            cout << ask(x) << "\n";
        }
    }
    return 0;
}
