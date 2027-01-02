// n 个点，n - 1 条老边连成一棵树，又加了 m 条新边。剪断一条老边和一条新边，让图断开，有几种剪法？
// 对应原库：class122/Code04_Network.java
// 测试链接：https://www.luogu.com.cn/problem/P10931
// 测试链接：https://ac.nowcoder.com/acm/problem/51254
//
// 输入：第一行 n m（n 最大 100000，m 最大 200000）；下面 n - 1 行，每行一条老边；下面 m 行，每行一条新边
// 输出：有几种剪法
// 样例输入：
// 9 2
// 1 2
// 1 3
// 2 4
// 2 5
// 3 6
// 4 7
// 4 8
// 7 9
// 9 5
// 7 2
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, H = 17;
vector<int> g[N], q;  // g 里只放老边，q 是从上往下的顺序
int dep[N], to[N][H];
int cnt[N];  // cnt[u]：u 和父亲之间的老边，被几条新边绕过去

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
    int n, m;
    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    build(1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        cnt[a]++;
        cnt[b]++;
        cnt[lca(a, b)] -= 2;  // 数的是边。x 和父亲之间的边，两边上来的都不走，所以减 2
    }
    long long ans = 0;  // 10 万条老边，每条最多 20 万种，乘起来 int 放不下
    for (int i = n - 1; i > 0; i--) {
        int u = q[i];
        if (cnt[u] == 0) ans += m;       // 剪断这条老边，就已经断开了，新边随便剪哪一条
        else if (cnt[u] == 1) ans += 1;  // 只有一条新边还连着，就剪它
        cnt[to[u][0]] += cnt[u];
    }
    cout << ans << "\n";
    return 0;
}
