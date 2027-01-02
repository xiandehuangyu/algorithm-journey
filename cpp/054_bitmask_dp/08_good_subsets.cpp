// 从数组里选一些数，乘起来以后，每个质因数都只有一个（至少有一个质因数），有几种选法。位置不同就算不同，取余
// 对应原库：class081/Code03_TheNumberOfGoodSubsets.java
// 测试链接：https://leetcode.cn/problems/the-number-of-good-subsets/
//
// 输入：第一行 n，第二行 n 个数（1 到 30）
// 输出：有几种，对 1000000007 取余
// 样例输入：
// 4
// 1 2 3 4
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int numberOfGoodSubsets(vector<int>& nums) {
    const int MOD = 1e9 + 7;
    const int p[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};  // 30 以内的质数，正好 10 个
    vector<int> cnt(31);
    for (int x : nums) cnt[x]++;
    vector<long long> dp(1 << 10);  // dp[s]：选出来的数，乘起来正好有 s 里的这些质因数，有几种选法
    dp[0] = 1;
    for (int v = 2; v <= 30; v++) {
        int mask = 0;  // v 有哪些质因数
        bool ok = true;
        for (int i = 0; i < 10; i++) {
            if (v % (p[i] * p[i]) == 0) ok = false;  // 自己就有两个一样的，不能选
            if (v % p[i] == 0) mask |= 1 << i;
        }
        if (!ok || cnt[v] == 0) continue;
        // 选一个 v，有 cnt[v] 种选法。s 去掉 mask 以后，里面没有 v 的质因数，这一轮不会改它，所以从小到大也可以
        for (int s = (1 << 10) - 1; s > 0; s--)
            if ((s & mask) == mask) dp[s] = (dp[s] + dp[s ^ mask] * cnt[v]) % MOD;
    }
    long long ans = 0;
    for (int s = 1; s < 1 << 10; s++) ans += dp[s];
    ans %= MOD;
    for (int i = 0; i < cnt[1]; i++) ans = ans * 2 % MOD;  // 每个 1，选不选都可以
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << numberOfGoodSubsets(a) << "\n";
    return 0;
}
