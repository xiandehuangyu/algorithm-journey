// 从数组里选一些数（可以一个都不选），加起来要能被 7 整除，最大是多少
// 对应原库：class071/Code02_MaxSumDividedBy7.java
// 测试链接：无（练习路线里的力扣 1262 几乎一样，只是把 7 换成了 3）
//
// 输入：第一行 n（1 到 100000），第二行 n 个数（0 到 1000000000）
// 输出：最大的和
// 样例输入：
// 4
// 3 5 6 10
// 样例输出：
// 21

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    // dp[r]：前面的数里选一些，加起来除以 7 余 r，最大是多少。-1 表示做不到
    vector<long long> dp(7, -1);
    dp[0] = 0;  // 一个都不选
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        vector<long long> nxt = dp;  // 不选 x，和原来一样
        for (int r = 0; r < 7; r++)
            if (dp[r] != -1) nxt[(r + x) % 7] = max(nxt[(r + x) % 7], dp[r] + x);  // 选 x
        dp = nxt;  // 必须另外开一个数组：直接改的话，x 可能会被加好几次
    }
    cout << dp[0] << "\n";
    return 0;
}
