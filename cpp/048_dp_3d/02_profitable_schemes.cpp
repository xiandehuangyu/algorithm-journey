// 第 i 个工作要 group[i] 个人，赚 profit[i]。选一些工作，总人数不超过 n，总利润至少 minProfit，有多少种选法
// 对应原库：class069/Code02_ProfitableSchemes.java
// 测试链接：https://leetcode.cn/problems/profitable-schemes/
//
// 输入：第一行 c n minProfit（c 个工作），接下来 c 行，每行两个数：要几个人、赚多少
// 输出：两种写法的答案（应该一样），对 1000000007 取余
// 样例输入：
// 2 5 3
// 2 2
// 2 3
// 样例输出：
// 2 2

#include <bits/stdc++.h>
using namespace std;

// 写法 1：完整的三维表
// ===== 提交区1开始 =====
int profitableSchemes(int n, int minProfit, vector<int>& group, vector<int>& profit) {
    const int MOD = 1000000007;
    int c = group.size();
    // dp[i][j][k]：前 i 个工作，人数不超过 j，利润至少还要 k，有几种选法
    vector<vector<vector<int>>> dp(c + 1, vector<vector<int>>(n + 1, vector<int>(minProfit + 1)));
    for (int j = 0; j <= n; j++) dp[0][j][0] = 1;  // 没有工作了，利润已经够了：什么都不选，1 种
    for (int i = 1; i <= c; i++)
        for (int j = 0; j <= n; j++)
            for (int k = 0; k <= minProfit; k++) {
                dp[i][j][k] = dp[i - 1][j][k];  // 不选
                // 选。赚多了没关系，还要的利润最少是 0，不能变成负的下标
                if (j >= group[i - 1])
                    dp[i][j][k] = (dp[i][j][k] + dp[i - 1][j - group[i - 1]][max(0, k - profit[i - 1])]) % MOD;
            }
    return dp[c][n][minProfit];
}
// ===== 提交区1结束 =====

// 写法 2：去掉第一维。提交时把 profitableSchemes2 改名为 profitableSchemes
// ===== 提交区2开始 =====
int profitableSchemes2(int n, int minProfit, vector<int>& group, vector<int>& profit) {
    const int MOD = 1000000007;
    vector<vector<int>> dp(n + 1, vector<int>(minProfit + 1));
    for (int j = 0; j <= n; j++) dp[j][0] = 1;
    for (int i = 0; i < (int)group.size(); i++)
        // 每个工作至少要 1 个人，所以用到的一定是更小的 j。j 从大到小，用的时候还没有被改
        for (int j = n; j >= group[i]; j--)
            for (int k = 0; k <= minProfit; k++)
                dp[j][k] = (dp[j][k] + dp[j - group[i]][max(0, k - profit[i])]) % MOD;
    return dp[n][minProfit];
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int c, n, minProfit;
    cin >> c >> n >> minProfit;
    vector<int> group(c), profit(c);
    for (int i = 0; i < c; i++) cin >> group[i] >> profit[i];
    cout << profitableSchemes(n, minProfit, group, profit) << " " << profitableSchemes2(n, minProfit, group, profit) << "\n";
    return 0;
}
