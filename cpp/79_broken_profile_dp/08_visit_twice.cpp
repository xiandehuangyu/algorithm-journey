// n 个地方，m 条路，从哪里出发都行，每个地方都要去，每个地方最多去两次，不用回来。最少走多远
// 对应原库：class126/Code03_TspTwice.java
// 测试链接：https://acm.hdu.edu.cn/showproblem.php?pid=3001
//
// 输入：很多组，读到文件结束。每组第一行 n m；接着 m 行，每行 a b c，a 和 b 之间有一条长 c 的路。n 最大 10
// 输出：每组一行，最少走多远。做不到就输出 -1
// 样例输入：
// 4 3
// 1 2 3
// 1 3 4
// 1 4 10
// 3 1
// 1 2 100
// 样例输出：
// 20
// -1
//
// 老的编译器也能用，所以不用 bits/stdc++.h，也不用新的写法

#include <algorithm>
#include <cstring>
#include <iostream>
using namespace std;

const int N = 10, S = 59049, INF = 1000000000;  // S：3 的 10 次方
int n, m, w[N][N], pw[N + 1];
int cnt[S][N];  // cnt[s][v]：s 是三进制的，第 v 位，就是 v 去过几次
int f[S][N];    // f[s][u]：每个地方去过几次是 s，现在在 u，最少走了多远

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    pw[0] = 1;
    for (int i = 1; i <= N; i++) pw[i] = pw[i - 1] * 3;
    for (int s = 0; s < S; s++)
        for (int v = 0; v < N; v++) cnt[s][v] = s / pw[v] % 3;  // 先算好，每一组都能用
    while (cin >> n >> m) {
        fill(&w[0][0], &w[0][0] + N * N, INF);
        for (int i = 0; i < m; i++) {
            int a, b, c;
            cin >> a >> b >> c;
            a--, b--;
            w[a][b] = w[b][a] = min(w[a][b], c);  // 两个地方之间，可能不止一条路
        }
        fill(&f[0][0], &f[0][0] + S * N, INF);
        for (int u = 0; u < n; u++) f[pw[u]][u] = 0;  // 从哪里出发都行，出发的地方算去过一次
        int ans = INF;
        for (int s = 1; s < pw[n]; s++) {  // 每走一步，s 都会变大，所以从小到大
            bool all = true;
            for (int v = 0; v < n; v++)
                if (!cnt[s][v]) all = false;
            for (int u = 0; u < n; u++) {
                if (f[s][u] == INF) continue;
                if (all) ans = min(ans, f[s][u]);  // 每个地方都去过了
                for (int v = 0; v < n; v++)
                    if (cnt[s][v] < 2 && w[u][v] < INF) {
                        int t = s + pw[v];  // v 多去一次，第 v 位加 1
                        f[t][v] = min(f[t][v], f[s][u] + w[u][v]);
                    }
            }
        }
        cout << (ans == INF ? -1 : ans) << "\n";
    }
    return 0;
}
