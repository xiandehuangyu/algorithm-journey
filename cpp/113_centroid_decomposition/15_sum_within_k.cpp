// 一棵有 n 个点的树，每个点有一个数，走一条边算 1 步。m 次操作：
// 0 x k：离 x 不超过 k 步的点，上面的数加起来是多少？
// 1 x y：把 x 的数改成 y。
// 对应原库：class185/Code01_Wave1.java、class185/Code01_Wave2.java
// 测试链接：https://www.luogu.com.cn/problem/P6329
//
// 输入：第一行 n m（最大都是 10 万）；第二行 n 个数（最大 1 万）；后面 n - 1 行，每行一条边；
//       再 m 行，每行一个操作。后两个数，都要先异或上一次打印的答案，才是真的（还没打印过，就异或 0）
// 输出：每次问一行
// 样例输入：
// 8 1
// 1 10 100 1000 10000 100000 1000000 10000000
// 1 2
// 1 3
// 2 4
// 2 5
// 3 6
// 3 7
// 3 8
// 0 3 1
// 样例输出：
// 11100101

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, LOG = 18;

struct Bit {  // 树状数组，下标是几步。几步可能是 0，所以都往后挪一格
    vector<int> t;

    void add(int i, int x) {
        for (i++; i < (int)t.size(); i += i & -i) t[i] += x;
    }

    int sum(int i) {  // 不超过 i 步的，加起来是多少。比最远的还远，就是全部
        int res = 0;
        for (i = min(i + 1, (int)t.size() - 1); i > 0; i -= i & -i) res += t[i];
        return res;
    }
};

int n, m, val[N];
int siz[N], fa[N], q[N];
bool del[N];
vector<int> g[N];
int up[N], lev[N];    // c 这一块，是拿掉谁切出来的，在第几层
int dis[LOG][N];      // dis[k][u]：第 k 层的时候，u 离自己那一块的重心有几步
Bit all[N], part[N];  // 都记着 c 这一块里的点。all[c] 按离 c 几步来记，part[c] 按离 up[c] 几步来记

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

// s 在哪一块里，就给那一块挑重心。这是第 k 层，上一层的重心是 p
void build(int s, int p, int k) {
    int c = centroid(s, k);
    up[c] = p, lev[c] = k;
    int len = walk(c, k);       // 找重心的时候，是从 s 走的。从 c 再走一遍，dis[k] 里才是离 c 几步
    all[c].t.resize(len + 1);   // 这一块有 len 个点，离 c 最远 len - 1 步
    part[c].t.resize(len + 2);  // 离上一层的重心，最远 len 步
    del[c] = true;
    for (int v : g[c])
        if (!del[v]) build(v, c, k + 1);
}

// x 的数多了 v。有 x 的那几块，从小到大，每一块的本子都改一下
void change(int x, int v) {
    for (int c = x; c; c = up[c]) {
        all[c].add(dis[lev[c]][x], v);
        if (up[c]) part[c].add(dis[lev[c] - 1][x], v);
    }
}

int ask(int x, int k) {
    int res = 0;
    for (int c = x, son = 0; c; son = c, c = up[c]) {
        int e = k - dis[lev[c]][x];  // 从 x 走到 c，还能再走 e 步
        if (e < 0) continue;         // 走不到 c。可是不能停：再上一层的重心，可能反而更近
        res += all[c].sum(e);
        if (son) res -= part[son].sum(e);  // 和 x 在同一边的，不用走到 c，在下面一层已经算过了
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> val[i];
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    build(1, 0, 1);
    for (int i = 1; i <= n; i++) change(i, val[i]);
    int last = 0;
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        x ^= last, y ^= last;
        if (op == 0) {
            last = ask(x, y);
            cout << last << "\n";
        } else {
            change(x, y - val[x]);
            val[x] = y;
        }
    }
    return 0;
}
