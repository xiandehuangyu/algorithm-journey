// n 个点，m 条边，边没有方向。拿走一个点，连着它的边也跟着没了，有的点就互相走不到了，这样的点叫割点。找出所有的割点
// 对应原库：class193/Code01_CutVertex1.java、class193/Code01_CutVertex2.java
// 测试链接：https://www.luogu.com.cn/problem/P3388
//
// 输入：第一行 n（最大 2 万）、m（最大 10 万）；后面 m 行，每行 x y，是一条边。这些点不一定都连在一起
// 输出：第一行，有几个割点；第二行，它们的编号，从小到大
// 样例输入：
// 6 7
// 1 2
// 1 3
// 1 4
// 2 5
// 3 5
// 4 5
// 5 6
// 样例输出：
// 1
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 20005;

int n, m;
vector<int> g[N];
int dfn[N], low[N], tim;
bool cut[N];  // u 是不是割点

void tarjan(int u, int s) {  // s：出发的点。最多 2 万层，可以用递归
    dfn[u] = low[u] = ++tim;
    int parts = (u != s);  // 拿走 u，剩下几片。不是出发的点，上面就有一片
    for (int v : g[u]) {   // 不用跳过过来的那条边：它只能回到上一个点，上一个点也要经过 u 才能到
        if (!dfn[v]) {
            tarjan(v, s);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) parts++;  // v 和它下面的点，回不到 u 的上面。拿走 u，它们就自己一片
        } else {
            low[u] = min(low[u], dfn[v]);  // 一定要写 dfn[v]，写成 low[v] 就错了
        }
    }
    cut[u] = parts >= 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    for (int u = 1; u <= n; u++)
        if (!dfn[u]) tarjan(u, u);
    cout << count(cut + 1, cut + n + 1, true) << "\n";
    for (int u = 1; u <= n; u++)
        if (cut[u]) cout << u << " ";
    cout << "\n";
    return 0;
}
