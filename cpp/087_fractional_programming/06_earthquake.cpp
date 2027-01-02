// n 个牧场，有 m 条路可以修，每条路有成本 c、时间 t。选几条，把所有的牧场连起来，就能得到 f 元
// 让：(f - 成本的和) ÷ 时间的和，最大。赚不到钱，就打印 0.0000
// 对应原库：class138/Code03_Earthquake.java
// 测试链接：https://www.luogu.com.cn/problem/P4951
//
// 输入：第一行 n（最大 400）m（最大 10000）f；接着 m 行，每行 u v c t。f、c、t 最大 20 亿
// 输出：最大是多少，保留四位小数
// 样例输入：
// 5 5 100
// 1 2 20 5
// 1 3 20 5
// 1 4 20 5
// 1 5 20 5
// 2 3 23 1
// 样例输出：
// 1.0625

#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;
    double c, t, w;  // 成本、时间，还有猜了 x 以后的长短
} e[10005];
int n, m, fa[405];
double f;

int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }

// 比值能不能到 x？也就是成本的和 + x × 时间的和，能不能不超过 f
// 把每条路的长短，都换成 成本 + x × 时间，要加起来最小，就是最小生成树
bool check(double x) {
    for (int i = 1; i <= m; i++) e[i].w = e[i].c + x * e[i].t;
    sort(e + 1, e + m + 1, [](const Edge& a, const Edge& b) { return a.w < b.w; });
    for (int i = 1; i <= n; i++) fa[i] = i;
    double sum = 0;
    for (int i = 1; i <= m; i++) {
        int a = find(e[i].u), b = find(e[i].v);
        if (a == b) continue;
        fa[a] = b;
        sum += e[i].w;
    }
    return sum <= f;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> f;
    for (int i = 1; i <= m; i++) cin >> e[i].u >> e[i].v >> e[i].c >> e[i].t;
    double l = 0, r = f;             // 时间的和最少是 1，所以比值不会超过 f
    for (int i = 1; i <= 60; i++) {  // 60 次以后，误差比 10 的 -8 次方还小
        double x = (l + r) / 2;
        if (check(x)) l = x;
        else r = x;
    }
    cout << fixed << setprecision(4) << l << "\n";  // 一次也没有做到，l 还是 0
    return 0;
}
