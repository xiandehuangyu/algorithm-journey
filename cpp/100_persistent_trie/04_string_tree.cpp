// 一棵树有 n 个点，每条边上有一个字符串。m 次问：从 u 走到 v 的路上，有几条边的字符串，开头是 s？
// 对应原库：class159/Code02_StringTree1.java、class159/Code02_StringTree2.java
// 测试链接：https://www.luogu.com.cn/problem/P6088
//
// 输入：第一行 n（最大 10^5）；后面 n - 1 行，每行两个点、它们中间的字符串；再一行 m（最大 10^5）；
//       后面 m 行，每行 u、v、s。字符串最长 10 个字母，都是小写
// 输出：每次问，打印一行
// 样例输入：
// 4
// 1 2 ab
// 2 4 ac
// 1 3 bc
// 3
// 1 4 a
// 3 4 b
// 3 2 ab
// 样例输出：
// 2
// 1
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, H = 17, T = N * 11;  // 每条边放一个字符串，新建一个头和最多 10 个点

vector<pair<int, string>> g[N];  // {去哪个点，边上的字符串}
int to[N][H], dep[N];            // to[u][p]：从 u 往上走 2^p 步，到哪里
int root[N];                     // root[u]：从根走到 u，路上的字符串都放进去
int tr[T][26], cnt[T], tot;

// 旧的头是 i。多放一个字符串 s，返回新的头
int add(int i, const string& s) {
    int head = ++tot, j = head;
    memcpy(tr[j], tr[i], sizeof tr[i]);  // 26 条路先都和旧的一样
    cnt[j] = cnt[i] + 1;
    for (char ch : s) {
        int c = ch - 'a';
        i = tr[i][c];
        j = tr[j][c] = ++tot;  // s 走的这一条，换成新的
        memcpy(tr[j], tr[i], sizeof tr[i]);
        cnt[j] = cnt[i] + 1;
    }
    return head;
}

// 开头是 s 的有几个。没有路了会走到 0 号点，cnt[0] 是 0，再往下还是 0
int ask(int i, const string& s) {
    for (char ch : s) i = tr[i][ch - 'a'];
    return cnt[i];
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
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        string s;
        cin >> u >> v >> s;
        g[u].push_back({v, s});
        g[v].push_back({u, s});
    }
    vector<int> q = {1};  // 从根开始，一层一层地走。走到 u 的时候，父亲的树已经有了
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (int p = 1; p < H; p++) to[u][p] = to[to[u][p - 1]][p - 1];
        for (auto& [v, s] : g[u])
            if (v != to[u][0]) {
                to[v][0] = u;
                dep[v] = dep[u] + 1;
                root[v] = add(root[u], s);  // 边上的字符串，算在下面的点上
                q.push_back(v);
            }
    }
    cin >> m;
    while (m--) {
        int u, v;
        string s;
        cin >> u >> v >> s;
        // 数的是边，从根到最近公共祖先的边都算了两次，都要减掉
        cout << ask(root[u], s) + ask(root[v], s) - 2 * ask(root[lca(u, v)], s) << "\n";
    }
    return 0;
}
