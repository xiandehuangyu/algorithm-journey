// 一张图，n 座城市，m 条路，随便两座城市都能互相走到。一开始，都不用重点发展。q 次变动，每次给一座城市：
// 不用的，变成要重点发展；要的，变成不用。每次变动以后问：有几座不用重点发展的城市，没有了它，要重点发展的还都能互相走到？
// 对应原库：class194/Code10_LandPlanning1.java、class194/Code10_LandPlanning2.java
// 测试链接：https://www.luogu.com.cn/problem/P10517
//
// 输入：第一行 n（最大 10 万）、m、q（最大都是 20 万）；后面 m 行，每行 u v，是一条路，可能重复；
//       后面 q 行，每行一座城市
// 输出：q 行，每行一个数
// 样例输入：
// 4 4 6
// 1 2
// 2 3
// 3 1
// 3 4
// 1
// 3
// 3
// 4
// 4
// 1
// 样例输出：
// 3
// 2
// 3
// 1
// 3
// 4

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
int at[N * 2];               // at[i]：排第 i 个的是谁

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
        at[pos[x]] = x;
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> q;
    cnt = n;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    tarjan(1);
    prepare();
    set<int> s;   // 要重点发展的城市，放的是排第几个
    int sum = 0;  // 按先后围成一圈，一共走多远
    while (q--) {
        int x;
        cin >> x;
        // 本来就有，就放不进去。不管是加还是拿，先都让 x 在里面，找它的左右邻居
        bool add = s.insert(pos[x]).second;
        auto it = s.find(pos[x]);
        int l = at[it == s.begin() ? *s.rbegin() : *prev(it)];
        int r = at[next(it) == s.end() ? *s.begin() : *next(it)];
        int more = dist(l, x) + dist(x, r) - dist(l, r);  // 有 x 和没有 x，差这么多
        if (add) sum += more;
        else sum -= more, s.erase(it);
        int must = 0;  // 要重点发展的，还有它们中间一定要经过的，一共几座
        if (!s.empty()) must = sum / 2 + (lca(at[*s.begin()], at[*s.rbegin()]) <= n);
        cout << n - must << "\n";  // 别的都可以没有
    }
    return 0;
}
