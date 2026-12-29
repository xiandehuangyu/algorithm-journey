// 一棵 n 个点的树，每条边有一种颜色，是 1 到 n 里的一个数
// f(u, v)：从 u 走到 v 的路上，正好只出现一次的颜色有几种
// 每两个不同的点都算一次 f（u 到 v 和 v 到 u 只算一次），一共加起来是多少？
// 对应原库：class166/Code04_UniqueOccurrences1.java、class166/Code04_UniqueOccurrences2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1681F
//
// 输入：第一行 n（最大 50 万）；下面 n - 1 行，每行两个点、一种颜色
// 输出：一个数
// 样例输入：
// 3
// 1 2 1
// 1 3 2
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

struct Edge {
    int a, b, c;
} e[N];
int n;
int from[N];  // 边按颜色排好以后，颜色 c 的边，是第 from[c] 条到第 from[c + 1] - 1 条
long long ans;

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

// 颜色是 l 到 r 的边，全都加上
void put(int l, int r) {
    for (int i = from[l]; i < from[r + 1]; i++) merge(e[i].a, e[i].b);
}

// 走到这里的时候，颜色是 l 到 r 的边都还没有加，别的颜色全都加上了
void go(int l, int r) {
    if (l == r) {
        // 只差颜色 l 的边。要正好只走过这条边，两头就只能在各自的那一堆里挑
        for (int i = from[l]; i < from[l + 1]; i++) ans += 1LL * sz[find(e[i].a)] * sz[find(e[i].b)];
        return;
    }
    int mid = (l + r) >> 1, old = top;
    put(mid + 1, r);  // 去左边，右边的那些颜色就都要在
    go(l, mid);
    while (top > old) undo();
    put(l, mid);  // 去右边，左边的那些颜色就都要在
    go(mid + 1, r);
    while (top > old) undo();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) cin >> e[i].a >> e[i].b >> e[i].c;
    sort(e + 1, e + n, [](const Edge& x, const Edge& y) { return x.c < y.c; });
    for (int c = 1, i = 1; c <= n + 1; c++) {
        while (i < n && e[i].c < c) i++;
        from[c] = i;
    }
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    go(1, n);
    cout << ans << "\n";
    return 0;
}
