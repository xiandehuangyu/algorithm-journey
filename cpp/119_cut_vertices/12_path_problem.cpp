// 一张图，n 个点，m 条边，随便两个点都能互相走到。有三个不一样的点 a、b、c：
// 能不能从 a 出发，经过 b，走到 c，而且一个点也不重复？
// 对应原库：class194/Code03_PathProblem1.java、class194/Code03_PathProblem2.java
// 测试链接：https://www.luogu.com.cn/problem/AT_abc318_g
// 测试链接：https://atcoder.jp/contests/abc318/tasks/abc318_g
//
// 输入：第一行 n、m（最大都是 20 万）；第二行 a b c；后面 m 行，每行 u v，是一条边
// 输出：能，打印 Yes；不能，打印 No
// 样例输入：
// 6 7
// 1 3 2
// 1 2
// 1 5
// 2 3
// 2 5
// 2 6
// 3 4
// 4 5
// 样例输出：
// Yes

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int n, m, a, b, c;
vector<int> g[N];
int cur[N], dfn[N], low[N], tim;
vector<int> sta;  // 走到了，还没有分好块的点

// 圆方树：1～n 是圆点，就是原来的点；从 n + 1 开始是方点，一块一个。加起来不到 2n 个
int cnt;          // 编号用到几了
int fa[N * 2];    // 上面是谁。圆点的上面是方点，方点的上面是圆点
vector<int> ord;  // 从下往上排：一个点下面的，都在它前面。这道题用不到，留着，和别的题一样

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
    cin >> n >> m >> a >> b >> c;
    cnt = n;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    tarjan(a);  // 从 a 出发，a 就在最上面。从 c 一直往上，就是 c 到 a 的路
    int x = c;
    while (x != a && x != fa[b]) x = fa[x];  // 碰到 b 上面的那一块，就停
    cout << (x == fa[b] ? "Yes" : "No") << "\n";
    return 0;
}
