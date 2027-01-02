// 一个连通的图，n 个点，n 条边，每个点有人流量。一条边的两头，不能都开店。开店的点，人流量加起来最大是几？再乘 k 打印
// 对应原库：class199/Code04_RingRoad1.java、class199/Code04_RingRoad2.java
// 测试链接：https://www.luogu.com.cn/problem/P1453
//
// 输入：第一行 n（最大 10 万）；第二行 n 个数，是 0～n-1 号点的人流量（最大 10^4）；
// 后面 n 行，每行一条边；最后一行 k，可以是小数
// 输出：一个数，保留一位小数
// 样例输入：
// 4
// 1 2 1 5
// 0 1
// 0 2
// 1 2
// 1 3
// 2
// 样例输出：
// 12.0

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, p[N], f[N], par[N];
vector<int> g[N];   // 断开一条边以后，剩下的树
int no[N], yes[N];  // u 和 u 下面的，最大是几：u 不开，u 开

int find(int u) {
    while (f[u] != u) u = f[u] = f[f[u]];
    return u;
}

// 拿 r 当树根，r 不开，最大是几
int go(int r) {
    vector<int> q = {r};
    par[r] = -1;
    for (int i = 0; i < n; i++) {
        int u = q[i];
        no[u] = 0, yes[u] = p[u];
        for (int v : g[u])
            if (v != par[u]) par[v] = u, q.push_back(v);
    }
    for (int i = n - 1; i; i--) {  // 倒过来，下面的先算
        int u = q[i], fa = par[u];
        no[fa] += max(no[u], yes[u]);
        yes[fa] += no[u];
    }
    return no[r];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) cin >> p[i], f[i] = i;
    int x = 0, y = 0;
    for (int i = 0; i < n; i++) {
        int u, v;
        cin >> u >> v;
        if (find(u) == find(v)) {  // 两头已经连上了，再加这一条，就成了环。所以它在环上，把它断开
            x = u, y = v;
            continue;
        }
        f[find(u)] = find(v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    double k;
    cin >> k;
    // x 和 y 不能都开，所以要么 x 不开，要么 y 不开。不管哪一种，断开的那条边都不用再管了
    int ans = max(go(x), go(y));
    printf("%.1f\n", ans * k);
    return 0;
}
