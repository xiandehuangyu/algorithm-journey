// n 个人，40 种帽子，每种一顶。每个人有喜欢的帽子，给每个人分一顶喜欢的，都不能一样，有几种分法。取余
// 对应原库：class081/Code01_NumberOfWaysWearDifferentHats.java
// 测试链接：https://leetcode.cn/problems/number-of-ways-to-wear-different-hats-to-each-other/
//
// 输入：第一行 n，接下来 n 行，每行先是个数，然后是喜欢的帽子
// 输出：有几种分法，对 1000000007 取余
// 样例输入：
// 2
// 3 3 5 1
// 2 3 5
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int numberWays(vector<vector<int>>& hats) {
    const int MOD = 1e9 + 7;
    int n = hats.size();
    vector<int> who[41];  // who[h]：喜欢帽子 h 的人
    for (int i = 0; i < n; i++)
        for (int h : hats[i]) who[h].push_back(i);
    // 人少（10 个）帽子多（40 种），所以用位表示人，一种一种帽子看
    vector<int> dp(1 << n);  // dp[s]：看过的帽子，正好分给了 s 里的人，有几种分法
    dp[0] = 1;
    for (int h = 1; h <= 40; h++)
        // 一顶帽子只能给一个人，和 01 背包一样，要从大到小：s 去掉一个人以后更小，还没有改过
        for (int s = (1 << n) - 1; s > 0; s--)
            for (int i : who[h])  // 这顶给 i，那么之前分好的，就是 s 去掉 i
                if (s >> i & 1) dp[s] = (dp[s] + dp[s ^ 1 << i]) % MOD;
    return dp[(1 << n) - 1];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> hats(n);
    for (auto& v : hats) {
        int k;
        cin >> k;
        v.resize(k);
        for (int& x : v) cin >> x;
    }
    cout << numberWays(hats) << "\n";
    return 0;
}
