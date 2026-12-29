// 一张连在一起的图，n 个点，m 条边。问 k 次：把这几条边（最多 4 条）拿掉，剩下的还是连在一起的吗？
// 每一问互相不影响，问完了，拿掉的边都放回去
// 对应原库：class166/Code06_ConnectedGraph1.java、class166/Code06_ConnectedGraph2.java
// 测试链接：https://www.luogu.com.cn/problem/P5227
//
// 输入：第一行 n（最大 10 万）、m（最大 20 万）；下面 m 行，每行两个点，第 i 行是第 i 条边；
//       再一行 k（最大 10 万）；下面 k 行，每行先是几条，后面是第几条
// 输出：k 行，还连在一起是 Connected，不是就是 Disconnected
// 样例输入：
// 4 5
// 1 2
// 2 3
// 3 4
// 4 1
// 2 4
// 3
// 1 5
// 2 2 3
// 2 1 2
// 样例输出：
// Connected
// Disconnected
// Connected

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, M = 200005;

int n, m, k, a[M], b[M];
int from[M];  // from[i]：第 i 条边，从第几问开始，又一直都在了
bool ans[N];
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
    if (x > y) return;  // 连着两问都拿掉了它，中间就是空的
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
    if (top == n - 1) {
        // 合并一次，就少一堆。合并了 n - 1 次，就全都连在一起了，这一格管的每一问都是
        for (int j = l; j <= r; j++) ans[j] = true;
    } else if (l < r) {
        int mid = (l + r) >> 1;
        go(i << 1, l, mid);
        go(i << 1 | 1, mid + 1, r);
    }
    while (top > old) undo();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) cin >> a[i] >> b[i], from[i] = 1;
    cin >> k;
    for (int i = 1; i <= k; i++) {
        int c, x;
        cin >> c;
        while (c--) {
            cin >> x;
            add(1, 1, k, from[x], i - 1, x);  // 到上一问为止，它都在
            from[x] = i + 1;                  // 只有这一问不在，下一问又在了
        }
    }
    for (int i = 1; i <= m; i++) add(1, 1, k, from[i], k, i);
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    go(1, 1, k);
    for (int i = 1; i <= k; i++) cout << (ans[i] ? "Connected\n" : "Disconnected\n");
    return 0;
}
