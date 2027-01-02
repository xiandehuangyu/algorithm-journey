// n 个地方，m 条单向的路，每条长 1。每秒可以走 1、2、4、8…… 条路，从 1 到 n 最少几秒
// 对应原库：class129/Code02_RanAway.java
// 测试链接：https://www.luogu.com.cn/problem/P1613
//
// 输入：第一行 n m；接着 m 行，每行 u v，有一条从 u 到 v 的路。一定能走到
// 输出：最少几秒
// 样例输入：
// 4 4
// 1 1
// 1 2
// 2 3
// 3 4
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 55, P = 31;  // 题目保证，最好的走法不超过 2^31 - 1 条路，一秒最多走 2^30 条
int n, m;
bool can[P][N][N];  // can[p][i][j]：从 i 到 j，能不能正好走 2^p 条路，也就是 1 秒
int d[N][N];        // d[i][j]：从 i 到 j，最少几秒

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    memset(d, 0x3f, sizeof d);
    while (m--) {
        int u, v;
        cin >> u >> v;
        can[0][u][v] = true;
        d[u][v] = 1;
    }
    // 走 2^p 条路，就是先走一半到 k，再走一半
    for (int p = 1; p < P; p++)
        for (int k = 1; k <= n; k++)
            for (int i = 1; i <= n; i++)
                for (int j = 1; j <= n; j++)
                    if (can[p - 1][i][k] && can[p - 1][k][j]) can[p][i][j] = true, d[i][j] = 1;
    // 1 秒能到的，当成一条长 1 的边，求最短路
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    cout << d[1][n] << "\n";
    return 0;
}
