// 一张连着的图，有 n 个点、m 条边，一开始一条边都没有，按给的先后，一条一条地加。
// 问 q 次：至少要加完前几条，编号从 l 到 r 的这些点，才全都连在一起？
// 对应原库：class164/Code05_UntilConnect1.java、class164/Code05_UntilConnect2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1706E
// 测试链接：https://codeforces.com/problemset/problem/1706/E
//
// 输入：第一行 t（最大 1000），有几组数据；每组第一行 n、m、q，下面 m 行每行一条边，再下面 q 行每行 l、r。
//       所有数据加起来，n 最大 10 万，m、q 最大都是 20 万
// 输出：每组数据一行，q 个数
// 样例输入：
// 3
// 2 1 2
// 1 2
// 1 1
// 1 2
// 5 5 5
// 1 2
// 1 3
// 2 4
// 3 4
// 3 5
// 1 4
// 3 4
// 2 2
// 2 5
// 3 5
// 3 2 1
// 1 3
// 2 3
// 1 3
// 样例输出：
// 0 1
// 3 3 0 5 5
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, H = 17;
int n, m, q, cnt;
int eu[N], ev[N];  // 第 i 条边的两头
int f[N], w[N];    // w[x]：建新点 x 的，是第几条边
int to[N][H], dep[N];
int mx[H][N];  // 第 72 章的 ST 表。mx[0][i]：i 和 i + 1，加完第几条边才连上

int find(int x) {
    while (f[x] != x) x = f[x] = f[f[x]];
    return x;
}

void build() {
    for (int i = 1; i <= 2 * n; i++) f[i] = i, to[i][0] = 0;  // 有好几组数据，上一组留下的父亲要清掉
    cnt = n;
    for (int i = 1; i <= m; i++) {  // 给的先后，就是从小到大，不用排序
        int a = find(eu[i]), b = find(ev[i]);
        if (a == b) continue;
        cnt++;
        f[a] = f[b] = cnt;
        to[a][0] = to[b][0] = cnt;
        w[cnt] = i;
    }
    for (int x = cnt; x >= 1; x--) {
        dep[x] = dep[to[x][0]] + 1;
        for (int p = 1; p < H; p++) to[x][p] = to[to[x][p - 1]][p - 1];
    }
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int p = 0; p < H; p++)
        if (d >> p & 1) a = to[a][p];
    if (a == b) return a;
    for (int p = H - 1; p >= 0; p--)
        if (to[a][p] != to[b][p]) a = to[a][p], b = to[b][p];
    return to[a][0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> m >> q;
        for (int i = 1; i <= m; i++) cin >> eu[i] >> ev[i];
        build();
        // l 到 r 全都连上，就是每两个挨着的都连上。所以先算好挨着的，再问一段里最大的
        for (int i = 1; i < n; i++) mx[0][i] = w[lca(i, i + 1)];
        for (int p = 1; p < H; p++)
            for (int i = 1; i + (1 << p) <= n; i++) {
                int j = i + (1 << (p - 1));  // 切成一样长的两半，后一半从 j 开始
                mx[p][i] = max(mx[p - 1][i], mx[p - 1][j]);
            }
        while (q--) {
            int l, r;
            cin >> l >> r;
            if (l == r) {
                cout << "0 ";  // 只有一个点，一条边都不用加
                continue;
            }
            int p = __lg(r - l);  // 从 l 到 r - 1，一共 r - l 对
            cout << max(mx[p][l], mx[p][r - (1 << p)]) << " ";
        }
        cout << "\n";
    }
    return 0;
}
