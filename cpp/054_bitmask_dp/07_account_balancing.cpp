// 一些人互相借了钱，最少转几次账，能全部还清。谁给谁转都可以
// 对应原库：class081/Code02_OptimalAccountBalancing.java
// 测试链接：https://leetcode.cn/problems/optimal-account-balancing/ （会员题）
//
// 输入：第一行有几笔，接下来每行三个数 x y a，表示 x 给了 y 一共 a 元（编号小于 12）
// 输出：最少几次
// 样例输入：
// 2
// 0 1 10
// 2 0 5
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minTransfers(vector<vector<int>>& transactions) {
    map<int, int> money;  // 每个人一共多出（正）或者少了（负）多少
    for (auto& t : transactions) {
        money[t[0]] -= t[2];
        money[t[1]] += t[2];
    }
    vector<int> a;
    for (auto& [who, x] : money)
        if (x) a.push_back(x);  // 正好是 0 的人，不用管
    int n = a.size();
    // 一组人加起来正好是 0，有 x 个人，x - 1 次就能还清。每多分出一组，就少一次
    // dp[s]：s 里的人，最多能分成几组，每组加起来都是 0（最后可以剩下一些不是 0 的）
    vector<int> dp(1 << n), sum(1 << n);
    for (int s = 1; s < 1 << n; s++) {
        for (int i = 0; i < n; i++)
            if (s >> i & 1) {
                sum[s] = sum[s ^ 1 << i] + a[i];
                dp[s] = max(dp[s], dp[s ^ 1 << i]);  // 最后加进来的是 i
            }
        if (sum[s] == 0) dp[s]++;  // 加进来以后正好是 0，剩下的那些人，就成了新的一组
    }
    return n - dp[(1 << n) - 1];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m;
    cin >> m;
    vector<vector<int>> t(m, vector<int>(3));
    for (auto& v : t)
        for (int& x : v) cin >> x;
    cout << minTransfers(t) << "\n";
    return 0;
}
