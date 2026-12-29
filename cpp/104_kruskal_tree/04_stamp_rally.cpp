// 一张连着的图，有 n 个点、m 条边。问 q 次：两个人从 x 和 y 出发，一共要走到 z 个不一样的点，两个人都走到的只算一个。
// 两个人走过的边里，编号最大的，最小可以是几？
// 对应原库：class164/Code03_StampRally1.java、class164/Code03_StampRally2.java
// 测试链接：https://www.luogu.com.cn/problem/AT_agc002_d
// 测试链接：https://atcoder.jp/contests/agc002/tasks/agc002_d
//
// 输入：第一行 n、m；下面 m 行，每行一条边；然后一行 q；下面 q 行，每行 x、y、z。
//       n、m、q 最大都是 10 万，z 在 3 到 n 之间
// 输出：q 行
// 样例输入：
// 5 6
// 2 3
// 4 5
// 1 2
// 1 3
// 1 4
// 1 5
// 6
// 2 4 3
// 2 4 4
// 2 4 5
// 1 3 3
// 1 3 4
// 1 3 5
// 样例输出：
// 1
// 2
// 3
// 1
// 5
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, H = 17;
int n, m, q, cnt;
int eu[N], ev[N];  // 第 i 条边的两头
int f[N], w[N], sz[N];
int to[N][H];

int find(int x) {
    while (f[x] != x) x = f[x] = f[f[x]];
    return x;
}

void build() {
    cnt = n;
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    for (int i = 1; i <= m; i++) {
        int a = find(eu[i]), b = find(ev[i]);
        if (a == b) continue;
        cnt++;
        f[a] = f[b] = f[cnt] = cnt;
        to[a][0] = to[b][0] = cnt;
        w[cnt] = i;
        sz[cnt] = sz[a] + sz[b];
    }
    for (int x = cnt; x >= 1; x--)
        for (int p = 1; p < H; p++) to[x][p] = to[to[x][p - 1]][p - 1];
}

// 只走前 k 条边，从 x 出发，能走到的点是谁的叶子
int jump(int x, int k) {
    for (int p = H - 1; p >= 0; p--)
        if (to[x][p] && w[to[x][p]] <= k) x = to[x][p];
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) cin >> eu[i] >> ev[i];
    build();
    cin >> q;
    while (q--) {
        int x, y, z;
        cin >> x >> y >> z;
        int l = 1, r = m;
        while (l < r) {  // 能走的边越多，走到的点就越多，所以可以二分
            int k = (l + r) / 2;
            int a = jump(x, k), b = jump(y, k);
            int c = a == b ? sz[a] : sz[a] + sz[b];  // 已经连在一起了，就是同一堆，只能算一次
            if (c >= z) r = k;
            else l = k + 1;
        }
        cout << l << "\n";
    }
    return 0;
}
