// 一张连在一起的图，n 个点，m 条边，每条边上写着一个数。一共 q 次操作，有三种：
// 1 x y w：在 x 和 y 之间加一条边，写着 w。加之前一定没有
// 2 x y：把 x 和 y 之间的边删掉。删之前一定有，删了以后，图还是连在一起的
// 3 x y：从 x 走到 y，路上的数全部异或起来，最小是多少？边可以走好几遍，走几遍就异或几遍
// 对应原库：class167/Code04_ShortestPathQueries1.java、class167/Code04_ShortestPathQueries2.java
// 测试链接：https://www.luogu.com.cn/problem/CF938G
//
// 输入：第一行 n、m（最大都是 20 万）；下面 m 行，每行 x y w，x < y，0 <= w < 2^30；
//       再一行 q（最大 20 万）；下面 q 行，每行一个操作
// 输出：每个操作 3，打印一行
// 样例输入：
// 5 5
// 1 2 3
// 2 3 4
// 3 4 5
// 4 5 6
// 1 5 1
// 5
// 3 1 5
// 1 1 3 1
// 3 1 5
// 2 1 5
// 3 1 5
// 样例输出：
// 1
// 1
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, M = 400005;

int n, m, q;
int a[M], b[M], w[M], from[M];  // 第 i 条边，从第几次开始有的
int qx[N], qy[N], ans[N];       // 第 i 次要是问，问的是哪两个点。不是问，qx[i] 就是 0
vector<int> g[N << 2];

int f[N], sz[N], st[N], top;
int d[N];  // d[x]：从 x 走到 f[x]，路上的数异或起来是多少

// x 的头是谁；从 x 走到头，路上的数异或起来是多少
pair<int, int> find(int x) {
    int s = 0;
    while (f[x] != x) s ^= d[x], x = f[x];
    return {x, s};
}

void undo() {
    int y = st[top--], x = f[y];
    f[y] = y, sz[x] -= sz[y], d[y] = 0;
}

void add(int i, int l, int r, int x, int y, int id) {
    if (x > y) return;
    if (x <= l && r <= y) {
        g[i].push_back(id);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) add(i << 1, l, mid, x, y, id);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, id);
}

// t 是线性基，里面放的是一个一个的圈。只有 30 个数，抄一份带下去，就不用退了
void go(int i, int l, int r, array<int, 30> t) {
    int old = top;
    for (int id : g[i]) {
        auto [x, p] = find(a[id]);
        auto [y, s] = find(b[id]);
        int v = p ^ s ^ w[id];
        if (x != y) {
            if (sz[x] < sz[y]) swap(x, y);
            f[y] = x, sz[x] += sz[y], d[y] = v;
            st[++top] = y;
            continue;
        }
        // 本来就能走到，再加这条边，就多出来一个圈，转一圈是 v
        for (int j = 29; j >= 0; j--) {
            if (!(v >> j & 1)) continue;
            if (!t[j]) {
                t[j] = v;
                break;
            }
            v ^= t[j];
        }
    }
    if (l == r) {
        if (qx[l]) {
            int v = find(qx[l]).second ^ find(qy[l]).second;  // 先随便走一条路
            for (int j = 29; j >= 0; j--) v = min(v, v ^ t[j]);
            ans[l] = v;
        }
    } else {
        int mid = (l + r) >> 1;
        go(i << 1, l, mid, t);
        go(i << 1 | 1, mid + 1, r, t);
    }
    while (top > old) undo();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    map<pair<int, int>, int> on;  // 现在有哪些边，每一条是第几条
    for (int i = 1; i <= m; i++) {
        cin >> a[i] >> b[i] >> w[i];
        from[i] = 1;
        on[{a[i], b[i]}] = i;
    }
    cin >> q;
    for (int i = 1; i <= q; i++) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) {
            m++;
            a[m] = x, b[m] = y, from[m] = i;
            cin >> w[m];
            on[{x, y}] = m;
        }
        if (op == 2) {
            auto it = on.find({x, y});
            add(1, 1, q, from[it->second], i - 1, it->second);
            on.erase(it);
        }
        if (op == 3) qx[i] = x, qy[i] = y;
    }
    for (auto [e, i] : on) add(1, 1, q, from[i], q, i);
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    go(1, 1, q, {});
    for (int i = 1; i <= q; i++)
        if (qx[i]) cout << ans[i] << "\n";
    return 0;
}
