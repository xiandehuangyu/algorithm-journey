// 一个连通的图，n 个点，n 条边，每条边有长度。两种操作：把第 x 条边的长度改成 y；问 x 和 y 最短隔多远
// 对应原库：class199/Code07_ShortestDistance_cpp_1.java、class199/Code07_ShortestDistance_cpp_2.java
// 对应原库：class199/Code07_ShortestDistance_java_1.java、class199/Code07_ShortestDistance_java_2.java
// 测试链接：https://www.luogu.com.cn/problem/P4949
//
// 输入：第一行 n 和 m（最大 10 万左右）；后面 n 行，每行一条边 u v w（w 是 0～5000）；
// 再后面 m 行，每行一个操作：1 x y 是改，2 x y 是问
// 输出：每个问题一个数
// 样例输入：
// 4 5
// 1 2 11
// 1 3 12
// 2 3 13
// 1 4 15
// 2 2 3
// 1 2 1
// 2 2 3
// 2 2 4
// 2 3 4
// 样例输出：
// 13
// 12
// 26
// 16

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int n, m, a[N], b[N], w[N];  // 第 i 条边连着 a[i] 和 b[i]
vector<int> g[N];            // 断开一条边以后，剩下的树
int f[N];                    // 并查集
int fa[N], dep[N], sz[N], son[N], top[N], dfn[N];
int c[N];  // 树状数组，放的是差分：一段都加，只要改两个地方；问一个数，就是问前缀和

int find(int x) {
    while (f[x] != x) x = f[x] = f[f[x]];
    return x;
}

void prepare(int root) {
    vector<int> order = {root};
    for (int i = 0; i < n; i++) {
        int u = order[i];
        for (int v : g[u])
            if (v != fa[u]) fa[v] = u, dep[v] = dep[u] + 1, order.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], p = fa[u];
        sz[u]++;
        sz[p] += sz[u];
        if (sz[u] > sz[son[p]]) son[p] = u;
    }
    top[root] = root, dfn[root] = 1;
    for (int u : order) {
        int next = dfn[u] + 1;
        if (son[u]) top[son[u]] = top[u], dfn[son[u]] = next, next += sz[son[u]];
        for (int v : g[u])
            if (v != fa[u] && v != son[u]) top[v] = v, dfn[v] = next, next += sz[v];
    }
}

void add(int x, int v) {
    for (; x <= n; x += x & -x) c[x] += v;
}

// u 往上的那条边，长了 v：u 下面的点，离树根都远了 v
void grow(int u, int v) {
    add(dfn[u], v);
    add(dfn[u] + sz[u], -v);
}

// 树根到 u 多远
int down(int u) {
    int ans = 0;
    for (int x = dfn[u]; x; x -= x & -x) ans += c[x];
    return ans;
}

// 在树上，u 到 v 多远
int dist(int u, int v) {
    int x = u, y = v;
    while (top[x] != top[y]) {
        if (dep[top[x]] < dep[top[y]]) swap(x, y);
        x = fa[top[x]];
    }
    return down(u) + down(v) - 2 * down(dep[x] < dep[y] ? x : y);  // 减去两遍：树根到最近公共祖先
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    iota(f, f + n + 1, 0);
    int cut = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i] >> b[i] >> w[i];
        if (find(a[i]) == find(b[i])) {  // 和题目 3 一样：两头已经连上了，这条边在环上，先不放进树里
            cut = i;
            continue;
        }
        f[find(a[i])] = find(b[i]);
        g[a[i]].push_back(b[i]);
        g[b[i]].push_back(a[i]);
    }
    int s = a[cut], t = b[cut];  // 断开的那条边，两头是 s 和 t
    prepare(s);                  // 拿 s 当树根，s 到别的点多远，down 一下就知道
    for (int i = 1; i <= n; i++) {
        if (i == cut) continue;
        if (fa[a[i]] == b[i]) swap(a[i], b[i]);  // 让 b[i] 是下面的那个
        grow(b[i], w[i]);
    }
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) {
            if (x != cut) grow(b[x], y - w[x]);
            w[x] = y;
        } else {
            int ans = dist(x, y);                           // 不走断开的那条边
            ans = min(ans, down(x) + w[cut] + dist(t, y));  // 从 s 走到 t
            ans = min(ans, dist(x, t) + w[cut] + down(y));  // 从 t 走到 s
            cout << ans << "\n";
        }
    }
    return 0;
}
