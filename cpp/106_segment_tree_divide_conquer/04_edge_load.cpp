// n 个点，一开始没有边。一共 q 次操作，有两种：
// A x y：在 x 和 y 之间加一条边，加之前 x 走不到 y
// Q x y：x 和 y 之间一定有一条边。现在有多少对点，走过去的路上要经过这条边？
// 对应原库：class166/Code05_GreatIntegration1.java、class166/Code05_GreatIntegration2.java
// 测试链接：https://www.luogu.com.cn/problem/P4219
//
// 输入：第一行 n、q（最大都是 10 万）；下面 q 行，每行一个操作
// 输出：每个操作 Q，打印一行
// 样例输入：
// 8 6
// A 2 3
// A 3 4
// A 3 8
// A 8 7
// A 6 5
// Q 3 8
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, q, a[N], b[N];
bool ask[N];  // 第 i 次是不是问
long long ans[N];
int from[N];  // from[i]：第 i 条边，从第几次开始，又一直都在了。第几次加的，就叫第几条
vector<int> g[N << 2];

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

void add(int i, int l, int r, int x, int y, int id) {
    if (x > y) return;
    if (x <= l && r <= y) {
        g[i].push_back(id);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) add(i << 1, l, mid, x, y, id);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, id);
}

void go(int i, int l, int r) {
    int old = top;
    for (int id : g[i]) merge(a[id], b[id]);
    if (l == r) {
        // 问的那条边，现在正好不在，两头是分开的两堆
        if (ask[l]) ans[l] = 1LL * sz[find(a[l])] * sz[find(b[l])];
    } else {
        int mid = (l + r) >> 1;
        go(i << 1, l, mid);
        go(i << 1 | 1, mid + 1, r);
    }
    while (top > old) undo();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    map<pair<int, int>, int> on;  // 每条边是第几次加的
    for (int i = 1; i <= q; i++) {
        char c;
        cin >> c >> a[i] >> b[i];
        if (a[i] > b[i]) swap(a[i], b[i]);
        if (c == 'A') {
            on[{a[i], b[i]}] = i;
            from[i] = i;
        } else {
            int id = on[{a[i], b[i]}];
            ask[i] = true;
            add(1, 1, q, from[id], i - 1, id);
            from[id] = i + 1;  // 问它的这一次，当它不在
        }
    }
    for (auto [e, i] : on) add(1, 1, q, from[i], q, i);
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    go(1, 1, q);
    for (int i = 1; i <= q; i++)
        if (ask[i]) cout << ans[i] << "\n";
    return 0;
}
