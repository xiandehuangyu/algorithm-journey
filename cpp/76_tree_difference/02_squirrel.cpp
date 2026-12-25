// n 个房间连成一棵树。维尼按照顺序参观：先去 a1，再去 a2，……，最后去 an。每走到一个房间，就吃掉那里的一块糖，路过也算。
// 最后走到 an 的时候不吃。每个房间最少要放几块糖？
// 对应原库：class122/Code02_SquirrelHome1.java、class122/Code02_SquirrelHome2.java
// 测试链接：https://www.luogu.com.cn/problem/P3258
//
// 输入：第一行 n（最大 300000）；第二行 n 个数，参观的顺序；下面 n - 1 行，每行两个连着的房间
// 输出：n 行，每个房间放几块糖
// 样例输入：
// 5
// 1 4 5 3 2
// 1 2
// 2 4
// 2 3
// 4 5
// 样例输出：
// 1
// 2
// 1
// 2
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 300005, H = 19;
vector<int> g[N], q;
int dep[N], to[N][H], cnt[N], a[N];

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
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    build(1);
    for (int i = 1; i < n; i++) {  // 从 a[i] 走到 a[i + 1]，路上每个房间加 1
        int x = lca(a[i], a[i + 1]);
        cnt[a[i]]++;
        cnt[a[i + 1]]++;
        cnt[x]--;
        cnt[to[x][0]]--;
    }
    for (int i = n - 1; i > 0; i--) cnt[to[q[i]][0]] += cnt[q[i]];
    // 从 a[2] 开始，每个 a[i] 都多算了一次：中间的，既是上一段的终点，又是下一段的起点；最后的，不用吃
    for (int i = 2; i <= n; i++) cnt[a[i]]--;
    for (int i = 1; i <= n; i++) cout << cnt[i] << "\n";
    return 0;
}
