// 给一个由 D 和 I 组成的字符串，把 0 到 n 排成一排，D 的位置要求后一个比前一个小，I 要求更大，有几种排法。取余
// 对应原库：class082/Code07_DiSequence.java
// 测试链接：https://leetcode.cn/problems/valid-permutations-for-di-sequence/
//
// 输入：一个字符串
// 输出：有几种，对 1000000007 取余
// 样例输入：
// DID
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int numPermsDISequence(string s) {
    const int MOD = 1e9 + 7;
    // dp[r]：现在排了 i 个数，最后一个在这 i 个里面，比它小的有 r 个，有几种排法
    // 只管谁大谁小，不管具体是几
    vector<int> dp = {1};  // 排了 1 个
    for (char c : s) {
        int i = dp.size();
        vector<int> sum(i + 1);  // sum[r] = dp[0] + ... + dp[r - 1]
        for (int r = 0; r < i; r++) sum[r + 1] = (sum[r] + dp[r]) % MOD;
        vector<int> next(i + 1);
        for (int r = 0; r <= i; r++)  // 新来的，比它小的有 r 个
            // I：前一个比它小，前一个的排名是 0 到 r - 1
            // D：前一个比它大，前一个的排名原来是 r 到 i - 1
            next[r] = c == 'I' ? sum[r] : (sum[i] - sum[r] + MOD) % MOD;
        dp = next;
    }
    int ans = 0;
    for (int x : dp) ans = (ans + x) % MOD;
    return ans;
}
// ===== 提交区结束 =====

int main() {
    string s;
    cin >> s;
    cout << numPermsDISequence(s) << "\n";
    return 0;
}
