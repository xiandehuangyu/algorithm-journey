// 一张图有 n 个点、m 条边，每个点上写着一个数，是 1 到 n，都不一样。做 q 次操作：
// 1 v：从 v 出发能走到的点里（算上自己），最大的数是几？打印，然后把那个点上的数改成 0
// 2 i：删掉第 i 条边。保证还没有被删过
// 对应原库：class164/Code06_GraphQueries1.java、class164/Code06_GraphQueries2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1416D
// 测试链接：https://codeforces.com/problemset/problem/1416/D
//
// 输入：第一行 n（最大 20 万）、m（最大 30 万）、q（最大 50 万）；第二行 n 个数；
//       下面 m 行，每行一条边；后面 q 行，每行一个操作
// 输出：每个操作 1，打印一行
// 样例输入：
// 5 4 6
// 1 2 5 4 3
// 1 2
// 2 3
// 1 3
// 4 5
// 1 1
// 2 1
// 2 3
// 1 1
// 1 2
// 1 2
// 样例输出：
// 5
// 1
// 2
// 0

#include <bits/stdc++.h>
using namespace std;

const int N = 400005, M = 300005, Q = 500005, H = 18;
struct Edge {
    int u, v, del;  // del：第几次操作被删掉。一直没有被删，就是 q + 1
} e[M];
int n, m, q, cnt;
int a[N], op[Q], x[Q];
int f[N], w[N], sz[N];
int ls[N], rs[N];  // 新点的两个孩子
int st[N];         // 把叶子排成一排，x 的子树里的叶子，从第几个开始。一共 sz[x] 个，一个挨着一个
int to[N][H];
int where[N];    // where[v]：写着 v 的点，排在第几个
int mx[N << 1];  // 线段树：一段里最大的数

int find(int i) {
    while (f[i] != i) i = f[i] = f[f[i]];
    return i;
}

void build() {
    // 倒着看，删边就变成了加边：越晚被删掉的，越早加进来
    sort(e + 1, e + m + 1, [](const Edge& s, const Edge& t) { return s.del > t.del; });
    cnt = n;
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    for (int i = 1; i <= m; i++) {
        int s = find(e[i].u), t = find(e[i].v);
        if (s == t) continue;
        cnt++;
        f[s] = f[t] = f[cnt] = cnt;
        to[s][0] = to[t][0] = cnt;
        w[cnt] = e[i].del;
        sz[cnt] = sz[s] + sz[t];
        ls[cnt] = s, rs[cnt] = t;
    }
    int next = 1;
    for (int i = cnt; i >= 1; i--) {
        if (!to[i][0]) st[i] = next, next += sz[i];                   // 是根：接在上一棵树的后面
        if (i > n) st[ls[i]] = st[i], st[rs[i]] = st[i] + sz[ls[i]];  // 左孩子的叶子排前面，右孩子的接着排
        for (int p = 1; p < H; p++) to[i][p] = to[to[i][p - 1]][p - 1];
    }
}

int jump(int u, int now) {  // 第 now 次操作的时候，从 u 能走到的点，是谁的叶子
    for (int p = H - 1; p >= 0; p--)
        if (to[u][p] && w[to[u][p]] > now) u = to[u][p];  // 比 now 晚，这条边现在还在
    return u;
}

void change(int i, int l, int r, int p, int v) {  // 第 p 个改成 v
    if (l == r) {
        mx[i] = v;
        return;
    }
    int mid = (l + r) / 2;
    if (p <= mid) change(i * 2, l, mid, p, v);
    else change(i * 2 + 1, mid + 1, r, p, v);
    mx[i] = max(mx[i * 2], mx[i * 2 + 1]);
}

int query(int i, int l, int r, int L, int R) {  // 第 L 到第 R 个里，最大的是几
    if (L <= l && r <= R) return mx[i];
    int mid = (l + r) / 2, ans = 0;
    if (L <= mid) ans = max(ans, query(i * 2, l, mid, L, R));
    if (R > mid) ans = max(ans, query(i * 2 + 1, mid + 1, r, L, R));
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> q;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= m; i++) {
        cin >> e[i].u >> e[i].v;
        e[i].del = q + 1;
    }
    for (int i = 1; i <= q; i++) {
        cin >> op[i] >> x[i];
        if (op[i] == 2) e[x[i]].del = i;
    }
    build();
    for (int i = 1; i <= n; i++) {
        where[a[i]] = st[i];
        change(1, 1, n, st[i], a[i]);
    }
    for (int i = 1; i <= q; i++) {
        if (op[i] == 2) continue;  // 边是哪一次被删的，已经写在树上了
        int u = jump(x[i], i);
        int v = query(1, 1, n, st[u], st[u] + sz[u] - 1);
        cout << v << "\n";
        if (v) change(1, 1, n, where[v], 0);
    }
    return 0;
}
