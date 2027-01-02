// 最近公共祖先，写法 1：倍增。一棵有 n 个点的树，根是 root。m 次问：a 和 b 的最近公共祖先是谁？
// 对应原库：class118/Code02_Multiply1.java、class118/Code02_Multiply2.java
// 测试链接：https://www.luogu.com.cn/problem/P3379
//
// 输入：第一行 n、m（最大都是 500000）、root；下面 n - 1 行，每行两个点，中间有一条边；下面 m 行，每行 a b
// 输出：m 行
// 样例输入：
// 9 3 1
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
// 1
// 2
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, H = 19;  // 最多往上走 499999 步，比 2 的 19 次方小，一共 19 种就够了
vector<int> g[N];
int dep[N];    // 在第几层。根是第 1 层，树的外面（0 号）是第 0 层
int to[N][H];  // to[u][p]：从 u 往上跳 2 的 p 次方步，到谁。跳出去了，就是 0

// 从根开始，一层一层往下走。不用递归：树可能是一条 50 万个点的链，递归太深，程序会崩溃
void build(int root) {
    vector<int> q = {root};
    dep[root] = 1;
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        // 上面的点都已经算好了，所以 u 的这一行可以一次算完
        for (int p = 1; p < H; p++) to[u][p] = to[to[u][p - 1]][p - 1];
        for (int v : g[u])
            if (v != to[u][0]) {  // 不要走回父亲那里
                to[v][0] = u;
                dep[v] = dep[u] + 1;
                q.push_back(v);
            }
    }
}

int lca(int a, int b) {
    // 第一步：深的那个往上跳，跳到一样深。差几层，就跳几步
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int p = 0; p < H; p++)
        if (d >> p & 1) a = to[a][p];
    if (a == b) return a;  // b 就是 a 的祖先
    // 第二步：一起跳。跳了还不是同一个点，才跳。是同一个点，就不跳：只知道它是公共祖先，不知道是不是最近的
    for (int p = H - 1; p >= 0; p--)
        if (to[a][p] != to[b][p]) {
            a = to[a][p];
            b = to[b][p];
        }
    return to[a][0];  // 现在停在"再走 1 步就碰到"的地方
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, root;
    cin >> n >> m >> root;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    build(root);
    while (m--) {
        int a, b;
        cin >> a >> b;
        cout << lca(a, b) << "\n";
    }
    return 0;
}
