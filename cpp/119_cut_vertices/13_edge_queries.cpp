// 一张图，n 个点，m 条边，随便两个点都能互相走到。q 次问：从 a 到 b，不重复经过点的走法，可能用到很多条边。
// 这些边里，有几条是断开了以后，a 和 b 还能互相走到的？
// 对应原库：class194/Code06_EdgeQueries1.java、class194/Code06_EdgeQueries2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1763F
// 测试链接：https://codeforces.com/problemset/problem/1763/F
//
// 输入：第一行 n、m（最大都是 20 万）；后面 m 行，每行 u v，是一条边，两个点之间最多一条；
//       再一行 q（最大 20 万）；后面 q 行，每行 a b
// 输出：q 行，每行一个数
// 样例输入：
// 10 11
// 1 2
// 2 3
// 3 4
// 4 5
// 5 3
// 2 7
// 7 9
// 9 10
// 10 6
// 6 7
// 1 8
// 5
// 1 4
// 5 10
// 3 5
// 2 8
// 7 10
// 样例输出：
// 3
// 7
// 3
// 0
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int n, m, q;
vector<int> g[N];
int cur[N], dfn[N], low[N], tim;
vector<int> sta;  // 走到了，还没有分好块的点

// 圆方树：1～n 是圆点，就是原来的点；从 n + 1 开始是方点，一块一个。加起来不到 2n 个
int cnt;          // 编号用到几了
int fa[N * 2];    // 上面是谁。圆点的上面是方点，方点的上面是圆点
vector<int> ord;  // 从下往上排：一个点下面的，都在它前面
int num[N * 2];   // 这一块里有几条边。圆点是 0
int sum[N * 2];   // 从最上面走到这里，经过的块里，一共有几条边能断开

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
    for (int u = 1; u <= n; u++)
        for (int v : g[u])
            if (dfn[v] < dfn[u]) num[fa[u]]++;  // 后走到的那一头，从哪一块里弹出来，这条边就在哪一块
    for (int i = cnt - 1; i >= 0; i--) {  // 从上往下加
        int x = ord[i];
        sum[x] = sum[fa[x]] + (num[x] > 1 ? num[x] : 0);  // 只有 1 条边的块，是割边，不能断开
    }
    cin >> q;
    while (q--) {
        int a, b;
        cin >> a >> b;
        int c = lca(a, b);
        // c 自己也在路上，只算一次，所以减去 c 的，再减去它上面的
        cout << sum[a] + sum[b] - sum[c] - sum[fa[c]] << "\n";
    }
    return 0;
}
