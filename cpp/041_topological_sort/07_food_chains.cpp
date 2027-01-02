// 食物网是一张有向无环图，u 到 v 的边表示 u 被 v 吃。从不吃别人的生物，到不被别人吃的生物，一共有几条食物链
// 对应原库：class060/Code01_FoodLines.java
// 测试链接：https://www.luogu.com.cn/problem/P4017 （整个文件直接提交）
//
// 输入：第一行 n m；接下来 m 行，每行 u v（1 <= n <= 5000，1 <= m <= 500000）
// 输出：食物链的条数，对 80112002 取余
// 样例输入：
// 5 7
// 1 2
// 1 3
// 2 3
// 3 5
// 2 5
// 4 5
// 3 4
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 5005, M = 500005, MOD = 80112002;
int head[N], nxt[M], to[M], cnt;
int in[N], q[N];
int ways[N];  // ways[x]：从最底层的生物走到 x，有几条不同的路

void addEdge(int u, int v) {
    nxt[++cnt] = head[u];
    to[cnt] = v;
    head[u] = cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    while (m--) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        in[v]++;
    }
    int l = 0, r = 0, ans = 0;
    for (int x = 1; x <= n; x++)
        if (in[x] == 0) q[r++] = x, ways[x] = 1;
    while (l < r) {
        int x = q[l++];
        // x 出队时，所有指向 x 的点都已经处理完了，所以 ways[x] 已经是最终的结果，可以放心地往后传
        if (!head[x]) ans = (ans + ways[x]) % MOD;  // 没有出边，是一条食物链的终点
        for (int e = head[x]; e; e = nxt[e]) {
            int y = to[e];
            ways[y] = (ways[y] + ways[x]) % MOD;
            if (--in[y] == 0) q[r++] = y;
        }
    }
    cout << ans << "\n";
    return 0;
}
