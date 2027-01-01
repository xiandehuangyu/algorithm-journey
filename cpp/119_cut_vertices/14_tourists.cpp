// 一张图，n 个城市，m 条路，随便两个城市都能互相走到。每个城市卖纪念品，各有各的价钱。q 次操作：
// 改一个城市的价钱；问从 a 走到 b，不重复经过城市，随便怎么走，最便宜能买到多少钱的
// 对应原库：class194/Code08_Tourists1.java、class194/Code08_Tourists2.java
// 测试链接：https://www.luogu.com.cn/problem/CF487E
// 测试链接：https://codeforces.com/problemset/problem/487/E
//
// 输入：第一行 n、m、q（最大都是 10 万）；后面 n 行，每行一个价钱（最大 10^9）；
//       后面 m 行，每行 u v，是一条路；后面 q 行：C a w，a 的价钱改成 w；A a b，问从 a 走到 b
// 输出：每次问，打印一行
// 样例输入：
// 7 9 4
// 1
// 2
// 3
// 4
// 5
// 6
// 7
// 1 2
// 2 5
// 1 5
// 2 3
// 3 4
// 2 4
// 5 6
// 6 7
// 5 7
// A 2 3
// A 6 4
// A 6 7
// A 3 3
// 样例输出：
// 2
// 1
// 5
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, q, w[N];
vector<int> g[N];
int cur[N], dfn[N], low[N], tim;
vector<int> sta;  // 走到了，还没有分好块的点

// 圆方树：1～n 是圆点，就是原来的点；从 n + 1 开始是方点，一块一个。加起来不到 2n 个
int cnt;          // 编号用到几了
int fa[N * 2];    // 上面是谁。圆点的上面是方点，方点的上面是圆点
vector<int> ord;  // 从下往上排：一个点下面的，都在它前面
multiset<int> prices[N];  // prices[p - n]：方点 p 下面的那些城市，各要多少钱。上面的那个城市，不放进来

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

// 把树切成链，和第 102 章一样，一条链连着排，交给线段树
int dep[N * 2], sz[N * 2], son[N * 2], top[N * 2];  // 第几层、子树有几个点、重儿子、链头
int pos[N * 2], at[N * 2], now;  // pos[x]：x 排第几个；at[i]：排第 i 个的是谁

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
        if (x == son[f]) continue;
        for (int y = x; y; y = son[y]) top[y] = x, pos[y] = ++now, at[now] = y;  // x 是链头，一条链连着排
    }
}

int mn[N * 8];  // 线段树，一段里最便宜的

int price(int x) { return x <= n ? w[x] : *prices[x - n].begin(); }

void build(int i, int l, int r) {
    if (l == r) {
        mn[i] = price(at[l]);
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    mn[i] = min(mn[i << 1], mn[i << 1 | 1]);
}

void change(int i, int l, int r, int x) {  // 排第 x 个的那个点，价钱变了
    if (l == r) {
        mn[i] = price(at[l]);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) change(i << 1, l, mid, x);
    else change(i << 1 | 1, mid + 1, r, x);
    mn[i] = min(mn[i << 1], mn[i << 1 | 1]);
}

int query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return mn[i];
    int mid = (l + r) >> 1, ans = INT_MAX;
    if (x <= mid) ans = query(i << 1, l, mid, x, y);
    if (y > mid) ans = min(ans, query(i << 1 | 1, mid + 1, r, x, y));
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> q;
    for (int i = 1; i <= n; i++) cin >> w[i];
    cnt = n;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    tarjan(1);
    prepare();
    for (int u = 2; u <= n; u++) prices[fa[u] - n].insert(w[u]);  // 1 是出发的点，上面没有方点
    build(1, 1, cnt);
    while (q--) {
        char op;
        int a, b;
        cin >> op >> a >> b;
        if (op == 'C') {
            if (a != 1) {  // 只改上面那个方点。下面的方点有好多个，一个也不用改
                auto& t = prices[fa[a] - n];
                t.erase(t.find(w[a]));  // 只删一个。写成 erase(w[a])，一样的价钱就全删掉了
                t.insert(b);
                change(1, 1, cnt, pos[fa[a]]);
            }
            w[a] = b;
            change(1, 1, cnt, pos[a]);
            continue;
        }
        int ans = INT_MAX;
        while (top[a] != top[b]) {
            if (dep[top[a]] < dep[top[b]]) swap(a, b);
            ans = min(ans, query(1, 1, cnt, pos[top[a]], pos[a]));
            a = fa[top[a]];
        }
        if (dep[a] > dep[b]) swap(a, b);
        ans = min(ans, query(1, 1, cnt, pos[a], pos[b]));
        if (a > n) ans = min(ans, w[fa[a]]);  // 在方点碰头，它上面的那个城市，也在这一块里
        cout << ans << "\n";
    }
    return 0;
}
