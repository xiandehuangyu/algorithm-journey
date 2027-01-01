// 一张图，n 个城镇，m 条路，随便两个城镇都能互相走到。对每个城镇 x：把连着 x 的路都断开，x 自己还在，
// 有几对 (a, b) 互相走不到了？(a, b) 和 (b, a) 算两对
// 对应原库：class194/Code04_Blockade1.java、class194/Code04_Blockade2.java
// 测试链接：https://www.luogu.com.cn/problem/P3469
//
// 输入：第一行 n（最大 10 万）、m（最大 50 万）；后面 m 行，每行 u v，是一条路
// 输出：n 行，第 x 行是断开 x 的答案
// 样例输入：
// 5 5
// 1 2
// 2 3
// 1 3
// 3 4
// 4 5
// 样例输出：
// 8
// 8
// 16
// 14
// 8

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
ll ans[N];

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
    tarjan(1);
    for (int x : ord) {  // 从下往上
        int f = fa[x];
        if (x <= n) {
            sz[x]++;
            ans[x] += (n - sz[x]) * (sz[x] - 1);  // 上面的一片，到别的片
            ans[x] += 2 * (n - 1);                // x 自己，和别的每个城镇都断开了
        } else {
            ans[f] += sz[x] * (n - 1 - sz[x]);  // 拿走 f，这个方点下面的，自己是一片
        }
        sz[f] += sz[x];
    }
    for (int i = 1; i <= n; i++) cout << ans[i] << "\n";
    return 0;
}
