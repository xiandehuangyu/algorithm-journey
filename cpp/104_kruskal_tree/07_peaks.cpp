// 一张图有 n 个点、m 条边，点上有一个数，边上也有一个数。
// 问 q 次：从 u 出发，只能走数不超过 x 的边，能走到的点里，第 k 大的数是几？没有这么多点，就打印 -1
// 对应原库：class164/Code07_Peaks1.java、class164/Code07_Peaks2.java
// 测试链接：https://www.luogu.com.cn/problem/P7834
//
// 输入：第一行 n（最大 10 万）、m、q（最大都是 50 万）；第二行 n 个数；
//       下面 m 行，每行一条边的两头和上面的数（数最大都是 10^9）；
//       后面 q 行，每行 u0、x0、k0（都不到 2^31）。设上一次的答案是 last（第一次，或者上一次打印的是 -1，就是 0），
//       真正的 u 是 (u0 ^ last) % n + 1，x 是 x0 ^ last，k 是 (k0 ^ last) % n + 1
// 输出：q 行
// 样例输入：
// 10 11 3
// 1 2 3 4 5 6 7 8 9 10
// 1 4 4
// 2 5 3
// 9 8 2
// 7 8 10
// 7 1 4
// 6 7 1
// 6 4 8
// 2 1 5
// 10 8 10
// 3 4 7
// 3 4 6
// 0 5 5
// 1 6 8
// 7 8 1
// 样例输出：
// 1
// -1
// 8

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, M = 500005, H = 17, T = 100005 * 18;
struct Edge {
    int u, v, w;
} e[M];
int n, m, q, cnt;
int a[N];
int f[N], w[N], sz[N], ls[N], rs[N];
int st[N], leaf[N];  // 把叶子排成一排：x 的叶子从第 st[x] 个开始，一共 sz[x] 个；第 i 个是 leaf[i]
int to[N][H];
int root[N], lc[T], rc[T], num[T], tot;  // 可持久化线段树，和第 99 章的题目 2 一样

int find(int x) {
    while (f[x] != x) x = f[x] = f[f[x]];
    return x;
}

void build() {
    sort(e + 1, e + m + 1, [](const Edge& x, const Edge& y) { return x.w < y.w; });
    cnt = n;
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    for (int i = 1; i <= m; i++) {
        int s = find(e[i].u), t = find(e[i].v);
        if (s == t) continue;
        cnt++;
        f[s] = f[t] = f[cnt] = cnt;
        to[s][0] = to[t][0] = cnt;
        w[cnt] = e[i].w;
        sz[cnt] = sz[s] + sz[t];
        ls[cnt] = s, rs[cnt] = t;
    }
    int next = 1;
    for (int x = cnt; x >= 1; x--) {
        if (!to[x][0]) st[x] = next, next += sz[x];
        if (x > n) st[ls[x]] = st[x], st[rs[x]] = st[x] + sz[ls[x]];
        else leaf[st[x]] = x;
        for (int p = 1; p < H; p++) to[x][p] = to[to[x][p - 1]][p - 1];
    }
}

int jump(int x, int limit) {
    for (int p = H - 1; p >= 0; p--)
        if (to[x][p] && w[to[x][p]] <= limit) x = to[x][p];
    return x;
}

int add(int i, int l, int r, int x) {
    int j = ++tot;
    lc[j] = lc[i], rc[j] = rc[i], num[j] = num[i] + 1;
    if (l == r) return j;
    int mid = (l + r) / 2;
    if (x <= mid) lc[j] = add(lc[i], l, mid, x);
    else rc[j] = add(rc[i], mid + 1, r, x);
    return j;
}

int kth(int u, int v, int l, int r, int k) {  // 第 v 棵比第 u 棵多出来的数里，第 k 大的
    if (l == r) return l;
    int mid = (l + r) / 2;
    int c = num[rc[v]] - num[rc[u]];  // 第 99 章找第 k 小，先看小的一半。这里找第 k 大，先看大的一半
    if (k <= c) return kth(rc[u], rc[v], mid + 1, r, k);
    return kth(lc[u], lc[v], l, mid, k - c);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> q;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) cin >> e[i].u >> e[i].v >> e[i].w;
    build();
    vector<int> b(a + 1, a + n + 1);  // 离散化：b[i - 1] 是第 i 小的数
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    int s = b.size();
    for (int i = 1; i <= n; i++) {  // 按叶子排的先后，一个一个放
        int x = lower_bound(b.begin(), b.end(), a[leaf[i]]) - b.begin() + 1;
        root[i] = add(root[i - 1], 1, s, x);
    }
    int last = 0;
    while (q--) {
        int u, x, k;
        cin >> u >> x >> k;
        u = (u ^ last) % n + 1;
        x ^= last;
        k = (k ^ last) % n + 1;
        u = jump(u, x);
        if (sz[u] < k) {
            last = 0;  // 题目说好了，打印 -1 以后，上一次的答案算 0
            cout << "-1\n";
        } else {
            last = b[kth(root[st[u] - 1], root[st[u] + sz[u] - 1], 1, s, k) - 1];
            cout << last << "\n";
        }
    }
    return 0;
}
