// n 个村庄，从 1 号出发，每个村庄正好去一次，最后回到 1 号，最短走多少（旅行商问题，TSP）
// 对应原库：class080/Code04_TSP1.java
// 测试链接：https://www.luogu.com.cn/problem/P1171 （整个文件直接提交）
//
// 输入：第一行 n，接下来 n 行 n 列，第 i 行第 j 个是从 i 到 j 的路程，来和回可以不一样
// 输出：最短的路程
// 样例输入：
// 3
// 0 2 1
// 1 0 2
// 2 1 0
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

int n;
int g[20][20];
int dp[1 << 20][20];  // dp[s][i]：去过的村庄是 s，现在在 i，最少走了多少

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) cin >> g[i][j];
    memset(dp, 0x3f, sizeof(dp));
    dp[1][0] = 0;  // 开始在 0 号，只去过它
    for (int s = 1; s < 1 << n; s++)
        for (int i = 0; i < n; i++) {
            if (dp[s][i] == 0x3f3f3f3f) continue;  // 没有这种走法，比如 i 不在 s 里
            for (int j = 0; j < n; j++)            // 下一个去 j
                if (!(s >> j & 1)) dp[s | 1 << j][j] = min(dp[s | 1 << j][j], dp[s][i] + g[i][j]);
        }
    int ans = INT_MAX;
    for (int i = 1; i < n; i++) ans = min(ans, dp[(1 << n) - 1][i] + g[i][0]);  // 都去过了，再回去
    cout << ans << "\n";
    return 0;
}
