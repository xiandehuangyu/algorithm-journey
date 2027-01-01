// 一张图，n 个城市，m 条路，随便两个城市都能互相走到。q 次问，每次给 k 个城市：
// 再拿走一个别的城市，让这 k 个城市里，有两个互相走不到。能拿走的，有几个？
// 对应原库：class194/Code09_StrategyGame1.java、class194/Code09_StrategyGame2.java
// 测试链接：https://www.luogu.com.cn/problem/P4606
//
// 输入：第一行，有几组数据（最多 10 组）。每组第一行 n（最大 10 万）、m（最大 20 万）；后面 m 行，每行 u v，
//       是一条路，可能重复；再一行 q（最大 10 万）；后面 q 行，先是 k，再是 k 个城市。一组里，k 加起来最多 20 万
// 输出：每次问，打印一行
// 样例输入：
// 2
// 7 6
// 1 2
// 1 3
// 2 4
// 2 5
// 3 6
// 3 7
// 3
// 2 1 2
// 3 2 3 4
// 4 4 5 6 7
// 6 6
// 1 2
// 1 3
// 2 3
// 1 4
// 2 5
// 3 6
// 4
// 3 1 2 3
// 3 1 2 6
// 3 1 5 6
// 3 4 5 6
// 样例输出：
// 0
// 1
// 3
// 0
// 1
// 2
// 3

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
int d[N * 2];                // 从最上面走到这里，经过几个圆点
int pos[N * 2], nxt[N * 2];  // pos[x]：x 排第几个，一棵子树连着排；nxt[x]：下一个孩子排第几个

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
        d[x] = d[f] + (x <= n);
        pos[x] = nxt[f];  // 上面给它留的位置
        nxt[f] += sz[x];  // 它的整棵子树排完，才轮到下一个孩子
        nxt[x] = pos[x] + 1;
    }
}

int lca(int a, int b) {
    while (top[a] != top[b]) {
        if (dep[top[a]] < dep[top[b]]) swap(a, b);
        a = fa[top[a]];
    }
    return dep[a] < dep[b] ? a : b;
}

// 每个圆点，记在它上面的那条边上，走过这条边，就算一次。从 a 走到 b，一共几次
int dist(int a, int b) { return d[a] + d[b] - 2 * d[lca(a, b)]; }

void clear() {  // 上一组数据留下来的，都清掉
    for (int i = 1; i <= n; i++) {
        g[i].clear();
        cur[i] = dfn[i] = 0;
    }
    fill(sz, sz + 2 * n + 1, 0);
    fill(son, son + 2 * n + 1, 0);
    sta.clear();
    ord.clear();
    tim = nxt[0] = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> m;
        clear();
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
            int k;
            cin >> k;
            vector<int> a(k);
            for (int& x : a) cin >> x;
            sort(a.begin(), a.end(), [](int x, int y) { return pos[x] < pos[y]; });
            int sum = dist(a[k - 1], a[0]);  // 围成一圈，最后一个要走回第一个
            for (int i = 1; i < k; i++) sum += dist(a[i - 1], a[i]);
            // 每条边走了两遍，所以除以 2。最上面的那个点，它上面的边没有走，是圆点就要补上。再减去给的 k 个
            cout << sum / 2 + (lca(a[0], a[k - 1]) <= n) - k << "\n";
        }
    }
    return 0;
}
