// 一个由 0、1 和 &、|、^ 组成的式子，随便加括号，有多少种加法能让结果是 result
// 对应原库：class076/Code06_BooleanEvaluation.java
// 测试链接：https://leetcode.cn/problems/boolean-evaluation-lcci/
//
// 输入：第一行式子，第二行 result（0 或者 1）
// 输出：有多少种
// 样例输入：
// 1^0|0|1
// 0
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int countEval(string s, int result) {
    int n = s.size();
    // dp[l][r][x]：l 到 r 这一段（两头都是数字），结果是 x 的有几种
    vector<vector<array<int, 2>>> dp(n, vector<array<int, 2>>(n));
    for (int l = n - 1; l >= 0; l -= 2) {  // 数字都在偶数位置，每次跳 2
        dp[l][l][s[l] - '0'] = 1;
        for (int r = l + 2; r < n; r += 2)
            for (int k = l + 1; k < r; k += 2)  // 最后算的是第 k 个符号
                for (int a = 0; a < 2; a++)
                    for (int b = 0; b < 2; b++) {
                        int x = s[k] == '&' ? (a & b) : s[k] == '|' ? (a | b) : (a ^ b);
                        dp[l][r][x] += dp[l][k - 1][a] * dp[k + 1][r][b];  // 左边是 a，右边是 b
                    }
    }
    return dp[0][n - 1][result];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int result;
    cin >> s >> result;
    cout << countEval(s, result) << "\n";
    return 0;
}
