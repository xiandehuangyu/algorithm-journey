// 有 n 个软件，编号 0 到 n - 1。除了 0 号，每个软件都依赖另外一个。装一个软件，要先把它依赖的都装上；
// 卸一个软件，要把依赖它的都卸掉。一开始都没有装。q 次操作，每次问：有几个软件变了
// 对应原库：class161/Code04_PackageManager1.java、class161/Code04_PackageManager2.java
// 测试链接：https://www.luogu.com.cn/problem/P2146
//
// 输入：第一行 n（最大 10 万）；第二行 n - 1 个数，是 1 号到 n - 1 号软件各依赖谁；第三行 q（最大 10 万）；
//       再 q 行，每行 install x（装 x）或者 uninstall x（卸 x）
// 输出：每次操作，打印一行，有几个软件变了
// 样例输入：
// 7
// 0 0 0 1 1 5
// 5
// install 5
// install 6
// uninstall 1
// install 4
// uninstall 0
// 样例输出：
// 3
// 1
// 3
// 2
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, q;
vector<int> g[N];
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N];
int sum[N << 2];  // 这一段里，装好的有几个
int to[N << 2];   // 欠孩子的账：-1 是没有欠，1 是全部装上，0 是全部卸掉

void prepare(int root) {
    vector<int> order = {root};
    dep[root] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : g[u]) fa[v] = u, dep[v] = dep[u] + 1, order.push_back(v);  // g 里只有孩子
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], f = fa[u];
        sz[u]++;
        sz[f] += sz[u];
        if (sz[u] > sz[son[f]]) son[f] = u;
    }
    top[root] = root, dfn[root] = 1;
    for (int u : order) {
        int next = dfn[u] + 1;
        if (son[u]) top[son[u]] = top[u], dfn[son[u]] = next, next += sz[son[u]];
        for (int v : g[u])
            if (v != son[u]) top[v] = v, dfn[v] = next, next += sz[v];
    }
}

void lazy(int i, int len, int v) {
    sum[i] = v * len;
    to[i] = v;
}

void down(int i, int l, int r) {
    if (to[i] == -1) return;
    int mid = (l + r) >> 1;
    lazy(i << 1, mid - l + 1, to[i]);
    lazy(i << 1 | 1, r - mid, to[i]);
    to[i] = -1;
}

void change(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) return lazy(i, r - l + 1, v);
    int mid = (l + r) >> 1;
    down(i, l, r);
    if (x <= mid) change(i << 1, l, mid, x, y, v);
    if (y > mid) change(i << 1 | 1, mid + 1, r, x, y, v);
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 2; i <= n; i++) {
        int f;
        cin >> f;
        g[f + 1].push_back(i);  // 编号都加 1，0 留着表示"没有"
    }
    prepare(1);
    fill(to, to + (n << 2), -1);
    cin >> q;
    while (q--) {
        string op;
        int x;
        cin >> op >> x;
        x++;
        int old = sum[1];  // 整棵树一共装了几个。改完再看一次，差多少，就是变了几个
        if (op == "install") {
            // 从 x 一直改到根，都是往上走，用不着比谁的链头深
            for (int u = x; u; u = fa[top[u]]) change(1, 1, n, dfn[top[u]], dfn[u], 1);
        } else {
            change(1, 1, n, dfn[x], dfn[x] + sz[x] - 1, 0);
        }
        cout << abs(sum[1] - old) << "\n";
    }
    return 0;
}
