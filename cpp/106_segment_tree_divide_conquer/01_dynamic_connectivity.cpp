// n 个点，一开始没有边。一共 m 次操作，有三种：
// 0 x y：在 x 和 y 之间加一条边，加之前一定没有
// 1 x y：把 x 和 y 之间的边删掉，删之前一定有
// 2 x y：现在从 x 能不能走到 y？
// 对应原库：class166/Code01_SegmentTreeDivideConquer1.java、class166/Code01_SegmentTreeDivideConquer2.java
// 测试链接：https://loj.ac/p/121
//
// 输入：第一行 n（最大 5000）、m（最大 50 万）；下面 m 行，每行一个操作
// 输出：每个操作 2，打印一行，能走到是 Y，不能是 N
// 样例输入：
// 200 5
// 2 123 127
// 0 123 127
// 2 123 127
// 1 127 123
// 2 123 127
// 样例输出：
// N
// Y
// N

#include <bits/stdc++.h>
using namespace std;

const int N = 5005, M = 500005;

int n, m, op[M], a[M], b[M];
bool ans[M];
vector<int> g[M << 2];  // g[i]：第 i 格上，挂着哪几条边。第几次加的，就叫第几条

int f[N], sz[N];  // 上一级是谁；这一堆有几个点
int st[N], top;   // 每合并一次，记下谁挂到了别人下面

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

// 第 i 格管着第 l 次到第 r 次。第 id 条边，从第 x 次到第 y 次一直都在，把它挂上去
void add(int i, int l, int r, int x, int y, int id) {
    if (x <= l && r <= y) {
        g[i].push_back(id);  // 这一格管的这些次里，它一直都在。挂在这里就够了，不用再往下
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) add(i << 1, l, mid, x, y, id);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, id);
}

// 走进第 i 格
void go(int i, int l, int r) {
    int old = top;
    for (int id : g[i]) merge(a[id], b[id]);
    if (l == r) {
        // 走到底了。第 l 次的时候有哪些边，一路上就正好加了哪些边
        if (op[l] == 2) ans[l] = find(a[l]) == find(b[l]);
    } else {
        int mid = (l + r) >> 1;
        go(i << 1, l, mid);
        go(i << 1 | 1, mid + 1, r);
    }
    while (top > old) undo();  // 要走出去了，在这里加的全都退掉
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    map<pair<int, int>, int> on;  // 现在有哪些边，每一条是第几次加的
    for (int i = 1; i <= m; i++) {
        cin >> op[i] >> a[i] >> b[i];
        if (a[i] > b[i]) swap(a[i], b[i]);  // 1 2 和 2 1 是同一条边
        if (op[i] == 0) on[{a[i], b[i]}] = i;
        if (op[i] == 1) {
            auto it = on.find({a[i], b[i]});
            add(1, 1, m, it->second, i - 1, it->second);
            on.erase(it);
        }
    }
    for (auto [e, i] : on) add(1, 1, m, i, m, i);  // 到最后都没有删掉的
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    go(1, 1, m);
    for (int i = 1; i <= m; i++)
        if (op[i] == 2) cout << (ans[i] ? "Y\n" : "N\n");
    return 0;
}
