// 一张连着的图，有 n 个点、m 条边，每条边有长度。问 q 次：给出几条边，有没有一棵最小生成树，把它们全都用上？
// 对应原库：class165/Code03_Envy1.java、class165/Code03_Envy2.java
// 测试链接：https://www.luogu.com.cn/problem/CF891C
// 测试链接：https://codeforces.com/problemset/problem/891/C
//
// 输入：第一行 n、m；下面 m 行，每行 u、v、w；然后一行 q；下面 q 行，每行先是一个数 k，后面 k 个不一样的数，是边的编号
//       n、m、q、w 最大都是 50 万，所有的 k 加起来，最大也是 50 万
// 输出：每问一行，能就打印 YES，不能就打印 NO
// 样例输入：
// 5 7
// 1 2 2
// 1 3 2
// 2 3 1
// 2 4 1
// 3 4 1
// 3 5 2
// 4 5 2
// 4
// 2 3 4
// 3 3 4 5
// 2 1 7
// 2 1 2
// 样例输出：
// YES
// NO
// YES
// NO

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

struct Edge {
    int u, v, w;
} e[N];
struct Ask {
    int u, v, w, id;  // 第 id 问里，有一条边是 u-v，长度是 w
} a[N];
int n, m, q, k;
bool no[N];  // no[i]：第 i 问，已经知道不行了

int f[N], sz[N];  // 上一级是谁；这一堆有几个点
int st[N], top;   // 每合并一次，记下谁挂到了别人下面

int find(int x) {
    while (f[x] != x) x = f[x];
    return x;
}

// 本来就在一堆，返回 false
bool merge(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return false;
    if (sz[x] < sz[y]) swap(x, y);
    f[y] = x, sz[x] += sz[y];
    st[++top] = y;
    return true;
}

void undo() {
    int y = st[top--], x = f[y];
    f[y] = y, sz[x] -= sz[y];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) cin >> e[i].u >> e[i].v >> e[i].w;
    cin >> q;
    for (int i = 1; i <= q; i++) {
        int c, x;
        cin >> c;
        while (c--) cin >> x, a[++k] = {e[x].u, e[x].v, e[x].w, i};
    }
    sort(e + 1, e + m + 1, [](const Edge& x, const Edge& y) { return x.w < y.w; });
    // 按长度从小到大。长度一样的，同一问的放在一起
    sort(a + 1, a + k + 1, [](const Ask& x, const Ask& y) { return tie(x.w, x.id) < tie(y.w, y.id); });
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    int j = 1;
    for (int l = 1, r; l <= k; l = r + 1) {
        // 从 l 到 r，是同一问、一样长的
        r = l;
        while (r < k && a[r + 1].w == a[l].w && a[r + 1].id == a[l].id) r++;
        // 更短的边全都加上，这些不用退
        while (j <= m && e[j].w < a[l].w) merge(e[j].u, e[j].v), j++;
        // 试着把这几条都加上。围成了一个圈，就不能都用上
        int old = top;
        for (int i = l; i <= r; i++)
            if (!merge(a[i].u, a[i].v)) no[a[i].id] = true;
        while (top > old) undo();  // 试完了，退回到试之前的样子
    }
    for (int i = 1; i <= q; i++) cout << (no[i] ? "NO\n" : "YES\n");
    return 0;
}
