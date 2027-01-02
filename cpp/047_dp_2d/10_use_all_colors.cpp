// n 个格子，每个格子涂 m 种颜色里的一种，m 种颜色都要用到，一共有多少种涂法，对 10^9 + 7 取余
// 对应原库：class068/Code04_FillCellsUseAllColorsWays.java、class068/Code04_OnlineJudge.java
// 测试链接：https://onlinejudge.u-aizu.ac.jp/problems/DPL_5_C （整个文件直接提交）
//           https://acm.hdu.edu.cn/showproblem.php?pid=7808
//
// 输入：每行两个整数 n m（1 <= n, m <= 5000），可能有多行，读到文件结束
// 输出：每行一个答案
// 样例输入：
// 4 3
// 样例输出：
// 36

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

int main() {
    int n, m;
    while (cin >> n >> m) {
        // dp[j]：前 i 个格子，正好用了 j 种颜色，有多少种涂法。
        // 完整的表是 5000 * 5000，存 int 要 100 MB，第 i 行只用到第 i - 1 行，所以只留一行
        vector<long long> dp(m + 1);
        dp[0] = 1;  // 0 个格子，用了 0 种颜色，是 1 种
        for (int i = 1; i <= n; i++) {
            // 用到上一行的 dp[j] 和 dp[j - 1]，所以 j 从大到小
            for (int j = m; j >= 1; j--)
                // 第 i 个格子：涂用过的颜色，有 j 种选法；涂新的颜色，前面用了 j - 1 种，还剩 m - (j - 1) 种
                dp[j] = (dp[j] * j + dp[j - 1] * (m - j + 1)) % MOD;
            dp[0] = 0;  // 有了格子，就不可能一种颜色都不用
        }
        cout << dp[m] << "\n";
    }
    return 0;
}
