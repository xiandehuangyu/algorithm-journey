// 一棵树有 n 个点，1 是根，每个点有一个数。m 次问，有两种：
// 1 x z：在 x 的子树里选一个数，和 z 异或，最大是多少？
// 2 x y z：在从 x 走到 y 的路上选一个数，和 z 异或，最大是多少？
// 对应原库：class159/Code03_PathDfnXor1.java、class159/Code03_PathDfnXor2.java
// 测试链接：https://www.luogu.com.cn/problem/P4592
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数；后面 n - 1 行，每行两个点，之间有一条边；
//       再 m 行，每行一次问。数和 z 都比 2^30 小
// 输出：每次问，打印一行
// 样例输入：
// 7 5
// 1 3 5 7 9 2 4
// 1 2
// 1 3
// 2 4
// 2 5
// 3 6
// 3 7
// 1 3 5
// 2 4 6 3
// 1 5 5
// 2 5 7 2
// 1 1 9
// 样例输出：
// 7
// 6
// 12
// 11
// 14

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, H = 17, B = 30, T = 2 * N * (B + 1);  // 每个点放两次：两种版本各一次

vector<int> g[N];
int a[N], to[N][H], dep[N], sz[N], dfn[N], id[N];
int path[N];  // path[u]：从根走到 u，路上的数
int sub[N];   // sub[i]：前 i 个走到的点，它们的数
int tr[T][2], cnt[T], tot;

int add(int i, int x) {
    int head = ++tot, j = head;
    cnt[j] = cnt[i] + 1;
    for (int b = B - 1; b >= 0; b--) {
        int c = x >> b & 1;
        tr[j][c ^ 1] = tr[i][c ^ 1];
        tr[j][c] = ++tot;
        i = tr[i][c], j = tr[j][c];
        cnt[j] = cnt[i] + 1;
    }
    return head;
}

int best(int u, int v, int x) {
    int ans = 0;
    for (int b = B - 1; b >= 0; b--) {
        int c = (x >> b & 1) ^ 1;
        if (cnt[tr[v][c]] > cnt[tr[u][c]]) ans |= 1 << b;
        else c ^= 1;
        u = tr[u][c], v = tr[v][c];
    }
    return ans;
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int p = 0; p < H; p++)
        if ((dep[u] - dep[v]) >> p & 1) u = to[u][p];
    if (u == v) return u;
    for (int p = H - 1; p >= 0; p--)
        if (to[u][p] != to[v][p]) u = to[u][p], v = to[v][p];
    return to[u][0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> q = {1};
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        path[u] = add(path[to[u][0]], a[u]);  // 接在父亲后面
        for (int p = 1; p < H; p++) to[u][p] = to[to[u][p - 1]][p - 1];
        for (int v : g[u])
            if (v != to[u][0]) to[v][0] = u, dep[v] = dep[u] + 1, q.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) sz[q[i]]++, sz[to[q[i]][0]] += sz[q[i]];
    dfn[1] = 1;
    for (int u : q) {
        id[dfn[u]] = u;
        int next = dfn[u] + 1;
        for (int v : g[u])
            if (v != to[u][0]) dfn[v] = next, next += sz[v];
    }
    for (int i = 1; i <= n; i++) sub[i] = add(sub[i - 1], a[id[i]]);  // 按走到的先后，一个一个放
    while (m--) {
        int op, x, y, z;
        cin >> op;
        if (op == 1) {
            cin >> x >> z;
            cout << best(sub[dfn[x] - 1], sub[dfn[x] + sz[x] - 1], z) << "\n";  // 子树是连续的一段
        } else {
            cin >> x >> y >> z;
            int f = to[lca(x, y)][0];
            // 拆成两半，每一半都是从下往上的一条，都带着最近公共祖先。求最大，算重了也不要紧
            cout << max(best(path[f], path[x], z), best(path[f], path[y], z)) << "\n";
        }
    }
    return 0;
}
