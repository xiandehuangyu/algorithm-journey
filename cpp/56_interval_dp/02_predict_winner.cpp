// 两个人轮流从数组的两头拿一个数，加到自己的分数里，都尽量让自己拿得多。先手的分数能不能不比后手少
// 对应原库：class076/Code02_PredictTheWinner.java
// 测试链接：https://leetcode.cn/problems/predict-the-winner/
//
// 输入：第一行 n，第二行 n 个数
// 输出：能输出 true，不能输出 false
// 样例输入：
// 4
// 1 5 233 7
// 样例输出：
// true

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
bool predictTheWinner(vector<int>& nums) {
    int n = nums.size();
    // dp[l][r]：只剩 l 到 r，现在轮到的这个人，最后能比对方多几分（可能是负的）
    vector<vector<int>> dp(n, vector<int>(n));
    for (int l = n - 1; l >= 0; l--) {
        dp[l][l] = nums[l];
        for (int r = l + 1; r < n; r++)
            // 我拿走一个，剩下的轮到对方，对方会比我多 dp[...]，所以要减去
            dp[l][r] = max(nums[l] - dp[l + 1][r], nums[r] - dp[l][r - 1]);
    }
    return dp[0][n - 1] >= 0;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << (predictTheWinner(nums) ? "true" : "false") << "\n";
    return 0;
}
