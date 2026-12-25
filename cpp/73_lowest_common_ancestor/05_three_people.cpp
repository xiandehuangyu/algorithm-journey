// 一棵有 n 个点的树。三个人分别站在 x、y、z，要到同一个点集合，走一条边花 1 块钱。在哪里集合，花的钱加起来最少？最少是多少？问 m 次
// 对应原库：class119/Code01_EmergencyAssembly1.java、class119/Code01_EmergencyAssembly2.java
// 测试链接：https://www.luogu.com.cn/problem/P4281
//
// 输入：第一行 n、m（最大都是 500000）；下面 n - 1 行，每行两个点，中间有一条边；下面 m 行，每行 x y z
// 输出：m 行，每行是在哪里集合、一共花多少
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
// 9 8 5
// 9 5 6
// 5 5 6
// 样例输出：
// 4 5
// 2 7
// 5 4

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, H = 19;
vector<int> g[N];
int dep[N], to[N][H];

// build 和 lca，和 03_lca_doubling.cpp 一样
void build(int root) {
    vector<int> q = {root};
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
    int n, m;
    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    build(1);  // 题目没有说根是谁，随便选一个就行
    while (m--) {
        int x, y, z;
        cin >> x >> y >> z;
        int a = lca(x, y), b = lca(y, z), c = lca(x, z);
        // 三个公共祖先里，一定有两个是一样的，剩下的一个就是集合的地方。一样的两个，异或以后抵消了，只留下另一个
        int p = a ^ b ^ c;
        // 三个人两两之间的路，加起来正好是答案的 2 倍，化简以后就是这个式子
        int sum = dep[x] + dep[y] + dep[z] - dep[a] - dep[b] - dep[c];
        cout << p << " " << sum << "\n";
    }
    return 0;
}
