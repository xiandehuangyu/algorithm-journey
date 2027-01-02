// 每次选两块石头 x <= y 撞在一起，剩下一块 y - x（是 0 就没有了）。最后最多剩一块，最小能是多少
// 对应原库：class073/Code04_LastStoneWeightII.java
// 测试链接：https://leetcode.cn/problems/last-stone-weight-ii/
//
// 输入：第一行 n，第二行 n 个正整数
// 输出：最后剩下的最小是多少，没有剩下就是 0
// 样例输入：
// 6
// 2 7 4 1 8 1
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int lastStoneWeightII(vector<int>& stones) {
    int sum = accumulate(stones.begin(), stones.end(), 0), half = sum / 2;
    // 分成两堆，两堆的差最小。所以小的那一堆，不超过一半，要尽量大：花费和价值都是自己的 01 背包
    vector<int> dp(half + 1);
    for (int x : stones)
        for (int j = half; j >= x; j--) dp[j] = max(dp[j], dp[j - x] + x);
    return sum - 2 * dp[half];  // 大的那堆减去小的那堆
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> stones(n);
    for (int& x : stones) cin >> x;
    cout << lastStoneWeightII(stones) << "\n";
    return 0;
}
