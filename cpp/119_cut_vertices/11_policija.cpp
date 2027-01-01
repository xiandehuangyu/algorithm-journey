// 一张图，n 个城市，m 条路，随便两个城市都能互相走到。q 次问，有两种：
// 断开一条路，a 和 b 还能不能互相走到？城市 c 不能走了，a 和 b 还能不能互相走到？
// 对应原库：class194/Code07_Policija1.java、class194/Code07_Policija2.java
// 测试链接：https://www.luogu.com.cn/problem/P4334
//
// 输入：第一行 n（最大 10 万）、m（最大 50 万）；后面 m 行，每行 u v，是一条路，两个城市之间最多一条；
//       再一行 q（最大 30 万）；后面 q 行：1 a b c d，断开 c 和 d 之间的路；2 a b c，c 不能走了
// 输出：q 行。还能走到，打印 yes；走不到了，打印 no
// 样例输入：
// 13 15
// 1 2
// 2 3
// 3 5
// 2 4
// 4 6
// 2 6
// 1 4
// 1 7
// 7 8
// 7 9
// 7 10
// 8 11
// 8 12
// 9 12
// 12 13
// 5
// 1 5 13 1 2
// 1 6 2 1 4
// 1 13 6 7 8
// 2 13 6 7
// 2 13 6 8
// 样例输出：
// yes
// yes
// yes
// no
// yes

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, q;
vector<int> g[N];
int cur[N], dfn[N], low[N], tim;
vector<int> sta;  // 走到了，还没有分好块的点

// 圆方树：1～n 是圆点，就是原来的点；从 n + 1 开始是方点，一块一个。加起来不到 2n 个
int cnt;          // 编号用到几了
int fa[N * 2];    // 上面是谁。圆点的上面是方点，方点的上面是圆点
vector<int> ord;  // 从下往上排：一个点下面的，都在它前面
int num[N * 2];   // 方点的下面，有几个圆点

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
    for (int u = 1; u <= n; u++) num[fa[u]]++;
    cin >> q;
    while (q--) {
        int op, a, b, c;
        cin >> op >> a >> b >> c;
        int p = c;        // 问的是圆方树上的哪个点
        bool cut = true;  // 没有了它，两边是不是就断开
        if (op == 1) {
            int d;
            cin >> d;
            // 这条路在哪一块里？后走到的那一头，从哪一块里弹出来，就是哪一块
            p = fa[dfn[c] > dfn[d] ? c : d];
            cut = num[p] == 1;  // 下面只有 1 个，加上上面的，是 2 个点、1 条边，才是割边
        }
        bool on = dist(a, p) + dist(p, b) == dist(a, b);  // p 在不在 a 到 b 的路上
        cout << (on && cut ? "no" : "yes") << "\n";
    }
    return 0;
}
