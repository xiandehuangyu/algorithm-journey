// n 个牛棚连成一棵树。有 k 次送牛奶，每次从 a 送到 b，路上经过的每个牛棚都算一次，两头也算。最忙的牛棚，一共算了几次？
// 对应原库：class122/Code01_MaxFlow1.java、class122/Code01_MaxFlow2.java
// 测试链接：https://www.luogu.com.cn/problem/P3128
//
// 输入：第一行 n k（n 最大 50000，k 最大 100000）；下面 n - 1 行，每行两个连着的牛棚；下面 k 行，每行一次的 a 和 b
// 输出：最忙的牛棚算了几次
// 样例输入：
// 9 3
// 1 2
// 1 3
// 2 4
// 2 5
// 3 6
// 4 7
// 4 8
// 7 9
// 9 6
// 5 9
// 4 8
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 50005, H = 16;
vector<int> g[N], q;   // q 是从上往下的顺序
int dep[N], to[N][H];  // 第 73 章的倍增：to[u][p] 是从 u 往上跳 2 的 p 次方步，到谁
int cnt[N];            // 先记变化，最后往上交，就是每个牛棚算了几次

void build(int root) {
    q = {root};
    dep[root] = 1;
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (int p = 1; p < H; p++) to[u][p] = to[to[u][p - 1]][p - 1];
        for (int v : g[u])
            if (v != to[u][0]) {
                to[v][0] = u;
                dep[v] = dep[u] + 1;
                q.push_back(v);
            }
    }
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int p = 0; p < H; p++)
        if (d >> p & 1) a = to[a][p];
    if (a == b) return a;
    for (int p = H - 1; p >= 0; p--)
        if (to[a][p] != to[b][p]) {
            a = to[a][p];
            b = to[b][p];
        }
    return to[a][0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    build(1);
    while (k--) {
        int a, b;
        cin >> a >> b;
        int x = lca(a, b);
        cnt[a]++;
        cnt[b]++;
        cnt[x]--;         // 两边上来的，在 x 碰头，x 多算了一次
        cnt[to[x][0]]--;  // 路到 x 为止，x 的父亲不算。x 是根的话，减在 0 号上，不要紧
    }
    int ans = 0;
    for (int i = n - 1; i >= 0; i--) {  // 从下往上，把孩子的加到父亲身上
        int u = q[i];
        ans = max(ans, cnt[u]);
        cnt[to[u][0]] += cnt[u];
    }
    cout << ans << "\n";
    return 0;
}
