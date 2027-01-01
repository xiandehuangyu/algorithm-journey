// 一张图，n 个城市，m 条线路，随便两个城市都能互相走到。q 次问：城市 k 没有了，s 和 t 是不是就断开了？
// 对应原库：class194/Code02_NetworkDamage1.java、class194/Code02_NetworkDamage2.java
// 测试链接：https://www.luogu.com.cn/problem/P3854
//
// 输入：第一行 n（最大 2 万）、m（最大 10 万）；后面 m 行，每行 u v，是一条线路；
//       再一行 q（最大 10 万）；后面 q 行，每行 s t k，三个都不一样
// 输出：q 行。断开了，打印 yes；没有断开，打印 no
// 样例输入：
// 5 6
// 1 2
// 1 3
// 2 3
// 3 4
// 3 5
// 4 5
// 3
// 1 5 3
// 1 5 4
// 4 5 3
// 样例输出：
// yes
// no
// no

#include <bits/stdc++.h>
using namespace std;

const int N = 20005;

int n, m, q;
vector<int> g[N];
int cur[N], dfn[N], low[N], tim;
vector<int> sta;  // 走到了，还没有分好块的点

// 圆方树：1～n 是圆点，就是原来的点；从 n + 1 开始是方点，一块一个。加起来不到 2n 个
int cnt;          // 编号用到几了
int fa[N * 2];    // 上面是谁。圆点的上面是方点，方点的上面是圆点
vector<int> ord;  // 从下往上排：一个点下面的，都在它前面

void tarjan(int s) {
    vector<int> path = {s};
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta.push_back(u);
        }
        if (cur[u] < (int)g[u].size()) {
            int v = g[u][cur[u]++];
            if (!dfn[v]) path.push_back(v);
            else low[u] = min(low[u], dfn[v]);
            continue;
        }
        int v = u;  // 走完了，退一步。刚走完的叫 v，它上面的那个点叫 u
        path.pop_back();
        if (path.empty()) break;
        u = path.back();
        low[u] = min(low[u], low[v]);
        if (low[v] >= dfn[u]) {  // 分出来一块，就多一个方点
            fa[++cnt] = u;       // u 还在栈里，它在方点的上面
            int x;
            do {
                x = sta.back();
                sta.pop_back();
                fa[x] = cnt;  // 弹出来的点，都在方点的下面
                ord.push_back(x);
            } while (x != v);
            ord.push_back(cnt);
        }
    }
    ord.push_back(s);  // 出发的点，在最上面
}

// 找最近公共祖先，和第 102 章一样，沿着链跳
int dep[N * 2], sz[N * 2], son[N * 2], top[N * 2];  // 第几层、子树有几个点、重儿子、链头

void prepare() {
    for (int x : ord) {  // 从下往上，下面的都算好了
        int f = fa[x];
        sz[x]++;
        sz[f] += sz[x];
        if (sz[x] > sz[son[f]]) son[f] = x;
    }
    for (int i = cnt - 1; i >= 0; i--) {  // 倒过来，从上往下，上面的都算好了
        int x = ord[i], f = fa[x];
        dep[x] = dep[f] + 1;
        top[x] = x == son[f] ? top[f] : x;
    }
}

int lca(int a, int b) {
    while (top[a] != top[b]) {
        if (dep[top[a]] < dep[top[b]]) swap(a, b);
        a = fa[top[a]];
    }
    return dep[a] < dep[b] ? a : b;
}

int dist(int a, int b) { return dep[a] + dep[b] - 2 * dep[lca(a, b)]; }  // 走几步

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    cnt = n;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    tarjan(1);
    prepare();
    cin >> q;
    while (q--) {
        int s, t, k;
        cin >> s >> t >> k;
        // 先去 k，再去 t，一步也没有多走，k 就在 s 到 t 的路上
        cout << (dist(s, k) + dist(k, t) == dist(s, t) ? "yes" : "no") << "\n";
    }
    return 0;
}
