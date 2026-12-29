// 一张连在一起的图，n 个点，m 条边，每条边上写着一个数。从里面挑出一棵生成树，
// 看树上的边都写着哪些数：从 0 开始数，第一个没有出现的，叫 mex。mex 最小能是多少？
// 对应原库：class166/Code03_MinimumMexTree1.java、class166/Code03_MinimumMexTree2.java
// 测试链接：https://www.luogu.com.cn/problem/P5631
//
// 输入：第一行 n（最大 100 万）、m（最大 200 万）；下面 m 行，每行两个点、边上的数（0 到 10 万）
// 输出：一个数
// 样例输入：
// 3 3
// 1 2 0
// 2 3 1
// 3 2 2
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005, M = 2000005, V = 100001;  // V 比所有的数都大，答案最大就是 V

struct Edge {
    int a, b, w;
} e[M];
int n, m;
int from[V + 2];  // 边按写的数排好以后，写着 w 的，是第 from[w] 条到第 from[w + 1] - 1 条

int f[N], sz[N], st[N], top;

int find(int x) {
    while (f[x] != x) x = f[x];
    return x;
}

void merge(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return;
    if (sz[x] < sz[y]) swap(x, y);
    f[y] = x, sz[x] += sz[y];
    st[++top] = y;
}

void undo() {
    int y = st[top--], x = f[y];
    f[y] = y, sz[x] -= sz[y];
}

// 写着 l 到 r 的边，全都加上
void put(int l, int r) {
    for (int i = from[l]; i < from[r + 1]; i++) merge(e[i].a, e[i].b);
}

// 走到这里的时候，写着 l 到 r 的边都还没有加，别的全都加上了
// l 到 r 里，哪些数可以不用？返回最小的那个，一个都没有就返回 -1
int go(int l, int r) {
    if (top == n - 1) return l;  // 写着 l 到 r 的一条都不用，就已经全都连上了
    if (l == r) return -1;
    int mid = (l + r) >> 1, old = top;
    put(mid + 1, r);
    int x = go(l, mid);  // 要最小的，所以先看左边
    while (top > old) undo();
    if (x != -1) return x;
    put(l, mid);
    x = go(mid + 1, r);
    while (top > old) undo();
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) cin >> e[i].a >> e[i].b >> e[i].w;
    sort(e + 1, e + m + 1, [](const Edge& x, const Edge& y) { return x.w < y.w; });
    for (int w = 0, i = 1; w <= V + 1; w++) {
        while (i <= m && e[i].w < w) i++;
        from[w] = i;
    }
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    cout << go(0, V) << "\n";
    return 0;
}
