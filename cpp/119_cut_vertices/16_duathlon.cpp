// 一张图，n 个路口，m 条路，不一定都连在一起。选三个不一样的路口 s、c、f，要能从 s 出发，经过 c，走到 f，
// 一个路口也不重复。有几种选法？
// 对应原库：class194/Code05_Duathlon1.java、class194/Code05_Duathlon2.java
// 测试链接：https://www.luogu.com.cn/problem/P4630
//
// 输入：第一行 n（最大 10 万）、m（最大 20 万）；后面 m 行，每行 u v，是一条路
// 输出：一个数
// 样例输入：
// 4 4
// 1 2
// 2 3
// 3 4
// 4 2
// 样例输出：
// 14

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;

int n, m;
vector<int> g[N];
int cur[N], dfn[N], low[N], tim;
vector<int> sta;  // 走到了，还没有分好块的点

// 圆方树：1～n 是圆点，就是原来的点；从 n + 1 开始是方点，一块一个。加起来不到 2n 个
int cnt;          // 编号用到几了
int fa[N * 2];    // 上面是谁。圆点的上面是方点，方点的上面是圆点
vector<int> ord;  // 从下往上排：一个点下面的，都在它前面
ll sz[N * 2];     // 下面一共有几个圆点，自己是圆点也算
ll num[N * 2];    // 方点的下面，紧挨着的有几个圆点
ll pairs[N * 2];  // 有几对圆点，中间的路要经过它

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
    fill(sz + 1, sz + n + 1, 1);
    ll ans = 0;
    for (int s = 1; s <= n; s++) {
        if (dfn[s]) continue;
        int before = tim;
        ord.clear();
        tarjan(s);
        ll tot = tim - before;  // 这一片，有几个路口
        for (int x : ord) {     // 从下往上
            int f = fa[x];
            if (x <= n) num[f]++;
            ll w = x <= n ? -1 : num[x] + 1;    // 方点写这一块有几个点，圆点写 -1
            pairs[x] += sz[x] * (tot - sz[x]);  // 一头在下面（自己也算），一头在外面
            ans += 2 * w * pairs[x];            // s 和 f 换一换，是另一种，所以乘 2
            pairs[f] += sz[f] * sz[x];          // 两头在 f 下面的两边。f 是圆点，一头也可以是它自己
            sz[f] += sz[x];
        }
    }
    cout << ans << "\n";
    return 0;
}
