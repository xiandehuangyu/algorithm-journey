// 一张图有 n 个点、m 条边，每条边上有一个数，都不一样。一开始 limit 是 0，做 q 次操作：
// 1 x：前面改过的数，现在全都生效，然后 limit 变成 x
// 2 x：只能走数不小于 limit 的边，从 x 出发，能走到几个点（算上自己）
// 3 x y：第 x 条边的数改成 y。先记着，等下一次操作 1 才生效
// 保证不管怎么改，数都不一样，而且谁大谁小的排名不变
// 对应原库：class164/Code02_Training1.java、class164/Code02_Training2.java
// 测试链接：https://www.luogu.com.cn/problem/P9638
//
// 输入：第一行 n、m、q（最大都是 40 万）；下面 m 行，每行 u、v、w（w 在 1 到 10^9 之间）；后面 q 行，每行一个操作
// 输出：每个操作 2，打印一行
// 样例输入：
// 7 6 7
// 1 2 292
// 1 3 274
// 1 4 221
// 1 5 156
// 3 4 42
// 3 6 40
// 1 30
// 3 4 50
// 2 6
// 3 3 250
// 3 1 298
// 1 280
// 2 1
// 样例输出：
// 6
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 800005, M = 400005, H = 19;
struct Edge {
    int u, v, w, id;
} e[M];
int n, m, q, cnt;
int f[N], w[N], sz[N];  // sz[x]：x 的子树里有几个叶子，也就是那一次合并完，这一堆有几个点
int to[N][H];
int at[M];  // at[i]：第 i 条边，写在哪个新点上。没有用上的是 0

int find(int x) {
    while (f[x] != x) x = f[x] = f[f[x]];
    return x;
}

void build() {
    // 能走的是不小于 limit 的，所以从大到小加。越往上，数越小
    sort(e + 1, e + m + 1, [](const Edge& a, const Edge& b) { return a.w > b.w; });
    cnt = n;
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    for (int i = 1; i <= m; i++) {
        int a = find(e[i].u), b = find(e[i].v);
        if (a == b) continue;
        cnt++;
        f[a] = f[b] = f[cnt] = cnt;
        to[a][0] = to[b][0] = cnt;
        w[cnt] = e[i].w;
        sz[cnt] = sz[a] + sz[b];  // 两堆都已经定下来了，当场就能加
        at[e[i].id] = cnt;
    }
    for (int x = cnt; x >= 1; x--)
        for (int p = 1; p < H; p++) to[x][p] = to[to[x][p - 1]][p - 1];
}

// 从 x 往上跳，只要上面的数还不小于 limit。停在哪里，能走到的点就是它的叶子
int jump(int x, int limit) {
    for (int p = H - 1; p >= 0; p--)
        if (to[x][p] && w[to[x][p]] >= limit) x = to[x][p];  // 上面还有点，数也够大，就跳上去
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> q;
    for (int i = 1; i <= m; i++) {
        cin >> e[i].u >> e[i].v >> e[i].w;
        e[i].id = i;
    }
    build();
    int limit = 0;
    vector<pair<int, int>> wait;  // 改了还没有生效的：{哪个新点, 改成几}
    while (q--) {
        int op, x;
        cin >> op >> x;
        if (op == 1) {
            for (auto [i, y] : wait) w[i] = y;  // 排名不变，合并的先后就不变，树也不变，只要改上面写的数
            wait.clear();
            limit = x;
        } else if (op == 2) {
            cout << sz[jump(x, limit)] << "\n";
        } else {
            int y;
            cin >> y;
            if (at[x]) wait.push_back({at[x], y});  // 没有用上的边，改了也没有影响
        }
    }
    return 0;
}
