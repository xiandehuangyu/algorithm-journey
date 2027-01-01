// n 台服务器，用线连着。a 和 b 要互相传消息。在中间的一台服务器上（不能是 a 和 b）装一个嗅探器，
// 不管消息怎么走，都要经过它。装在哪一台
// 对应原库：class193/Code03_Sniffer1.java、class193/Code03_Sniffer2.java
// 测试链接：https://www.luogu.com.cn/problem/P5058
//
// 输入：第一行 n（最大 20 万）；后面每行 i j，是一条线，最多 50 万条，读到 0 0 就结束；最后一行 a b
// 输出：装在哪一台。有好几台都行，打印编号最小的；一台也没有，打印 No solution
// 样例输入：
// 5
// 2 1
// 2 5
// 1 4
// 5 3
// 2 3
// 5 1
// 0 0
// 4 2
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int n, a, b;
vector<int> g[N];
int cur[N], dfn[N], low[N], tim;
int fa[N];  // 第一次走到 u，是从哪个点过来的。出发的点没有，是 0

void tarjan(int s) {
    vector<int> path = {s};  // 手里的路，从 s 走到 path.back()。点很多，不用递归
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) dfn[u] = low[u] = ++tim;
        if (cur[u] < (int)g[u].size()) {
            int v = g[u][cur[u]++];
            if (!dfn[v]) {
                fa[v] = u;
                path.push_back(v);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
            continue;
        }
        path.pop_back();  // 退一步
        if (!path.empty()) low[path.back()] = min(low[path.back()], low[u]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    int i, j;
    while (cin >> i >> j && i) {
        g[i].push_back(j);
        g[j].push_back(i);
    }
    cin >> a >> b;
    tarjan(a);  // 从 a 出发，a 就在最上面

    int ans = n + 1;
    for (int v = b; fa[v]; v = fa[v]) {  // 从 b 开始，顺着来的路，一步一步退回 a
        int u = fa[v];
        // b 就在 v 这边。v 这边回不到 u 的上面，拿走 u，a 和 b 就断开了
        if (u != a && low[v] >= dfn[u]) ans = min(ans, u);
    }
    if (ans <= n) cout << ans << "\n";
    else cout << "No solution\n";
    return 0;
}
