// 旅行商问题，省一半空间的写法：出发的村庄不放进集合里，它一定是第一个
// 对应原库：class080/Code04_TSP2.java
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
int dp[1 << 19][19];  // 第 i 位表示村庄 i + 1。只有 2¹⁹ × 19 个，上一种写法要 2²⁰ × 20 个

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) cin >> g[i][j];
    n--;  // 除了出发的，还有几个
    memset(dp, 0x3f, sizeof(dp));
    for (int i = 0; i < n; i++) dp[1 << i][i] = g[0][i + 1];  // 第一步去哪里
    for (int s = 1; s < 1 << n; s++)
        for (int i = 0; i < n; i++) {
            if (!(s >> i & 1)) continue;
            for (int j = 0; j < n; j++)
                if (!(s >> j & 1)) dp[s | 1 << j][j] = min(dp[s | 1 << j][j], dp[s][i] + g[i + 1][j + 1]);
        }
    int ans = INT_MAX;
    for (int i = 0; i < n; i++) ans = min(ans, dp[(1 << n) - 1][i] + g[i + 1][0]);
    cout << ans << "\n";
    return 0;
}
