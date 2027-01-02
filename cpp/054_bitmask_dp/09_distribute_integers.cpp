// 每个顾客要若干个一样的数，不同的顾客可以一样也可以不一样。数组里的数够不够分给所有的顾客
// 对应原库：class081/Code04_DistributeRepeatingIntegers.java
// 测试链接：https://leetcode.cn/problems/distribute-repeating-integers/
//
// 输入：第一行 n m，第二行 n 个数，第三行是 m 个顾客各要几个
// 输出：能输出 true，不能输出 false
// 样例输入：
// 4 2
// 1 1 2 2
// 2 2
// 样例输出：
// true

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
bool canDistribute(vector<int>& nums, vector<int>& quantity) {
    int m = quantity.size();
    map<int, int> cnt;  // 每种数有几个，数是多少没有关系
    for (int x : nums) cnt[x]++;
    vector<int> sum(1 << m);  // sum[s]：s 里的顾客，一共要几个
    for (int s = 1; s < 1 << m; s++)
        for (int i = 0; i < m; i++)
            if (s >> i & 1) sum[s] = sum[s ^ 1 << i] + quantity[i];
    vector<bool> dp(1 << m);  // dp[s]：用看过的数，能不能满足 s 里的顾客
    dp[0] = true;
    for (auto& [x, c] : cnt)
        for (int s = (1 << m) - 1; s > 0; s--)
            // 这种数分给 t 里的顾客，t 是 s 的一部分。(t - 1) & s 就是下一个更小的一部分
            for (int t = s; t > 0 && !dp[s]; t = (t - 1) & s)
                if (sum[t] <= c && dp[s ^ t]) dp[s] = true;
    return dp[(1 << m) - 1];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> a(n), q(m);
    for (int& x : a) cin >> x;
    for (int& x : q) cin >> x;
    cout << (canDistribute(a, q) ? "true" : "false") << "\n";
    return 0;
}
