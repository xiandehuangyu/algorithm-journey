// 一群人先随便排成一列，再一个一个进队：比前一个进来的人高，就站到最右边；矮，就站到最左边。
// 给出最后的队形，问一开始的排法有多少种
// 对应原库：class077/Code03_HeightAndChoir.java
// 测试链接：https://www.luogu.com.cn/problem/P3205 （整个文件直接提交）
//
// 输入：第一行 n，第二行 n 个不同的身高，是最后的队形
// 输出：有多少种，对 19650827 取余
// 样例输入：
// 4
// 1701 1702 1703 1704
// 样例输出：
// 8

#include <bits/stdc++.h>
using namespace std;

const int MOD = 19650827;
int h[1005];
int dp[1005][1005][2];  // dp[l][r][0]：站好的正好是 l 到 r，最后进来的是 l，有几种。[1]：最后进来的是 r

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> h[i];
    for (int l = n; l >= 1; l--) {
        dp[l][l][0] = 1;  // 只有一个人，是一种。只记在 [0] 里，不要两边都记，不然会数两遍
        for (int r = l + 1; r <= n; r++) {
            // 最后进来的是 l：他在最左边，所以比前一个进来的矮。前一个是 l + 1，或者是 r
            if (h[l] < h[l + 1]) dp[l][r][0] += dp[l + 1][r][0];
            if (h[l] < h[r]) dp[l][r][0] += dp[l + 1][r][1];
            // 最后进来的是 r：他在最右边，所以比前一个进来的高。前一个是 l，或者是 r - 1
            if (h[r] > h[l]) dp[l][r][1] += dp[l][r - 1][0];
            if (h[r] > h[r - 1]) dp[l][r][1] += dp[l][r - 1][1];
            dp[l][r][0] %= MOD;
            dp[l][r][1] %= MOD;
        }
    }
    cout << (dp[1][n][0] + dp[1][n][1]) % MOD << "\n";
    return 0;
}
