// 从数组里按顺序选一些数（不用连续），要一个比一个大，最多能选几个。再求"后面的不比前面的小"时，最多几个
// 对应原库：class072/Code01_LongestIncreasingSubsequence.java
// 测试链接：https://leetcode.cn/problems/longest-increasing-subsequence/
//
// 输入：第一行 n，第二行 n 个数
// 输出：前两个数是最长递增子序列的长度（两种写法，应该一样），第三个数是最长不下降子序列的长度
// 样例输入：
// 8
// 2 5 3 7 3 101 18 18
// 样例输出：
// 4 4 5

#include <bits/stdc++.h>
using namespace std;

// 写法 1：O(n^2)，好想
// ===== 提交区1开始 =====
int lengthOfLIS(vector<int>& nums) {
    int n = nums.size(), ans = 0;
    vector<int> dp(n, 1);  // dp[i]：必须以第 i 个结尾，最长有多长。只选自己，是 1
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++)
            if (nums[j] < nums[i]) dp[i] = max(dp[i], dp[j] + 1);  // 接在第 j 个的后面
        ans = max(ans, dp[i]);
    }
    return ans;
}
// ===== 提交区1结束 =====

// 写法 2：O(n log n)。提交时把 lengthOfLIS2 改名为 lengthOfLIS
// ===== 提交区2开始 =====
int lengthOfLIS2(vector<int>& nums) {
    vector<int> ends;  // ends[i]：长度是 i + 1 的递增子序列，最后一个数最小能是多少。一定从小到大
    for (int x : nums) {
        int p = lower_bound(ends.begin(), ends.end(), x) - ends.begin();  // 第一个 >= x 的位置
        if (p == (int)ends.size()) ends.push_back(x);  // 都比 x 小，接在最长的后面，多了一个
        else ends[p] = x;                              // 换成更小的 x，以后更容易接
    }
    return ends.size();
}
// ===== 提交区2结束 =====

// 可以相等：只把 lower_bound 换成 upper_bound，也就是第一个 > x 的位置。
// 因为和 x 相等的，后面还可以再接一个 x，不能把它换掉
int lengthOfNonDecreasing(vector<int>& nums) {
    vector<int> ends;
    for (int x : nums) {
        int p = upper_bound(ends.begin(), ends.end(), x) - ends.begin();
        if (p == (int)ends.size()) ends.push_back(x);
        else ends[p] = x;
    }
    return ends.size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << lengthOfLIS(nums) << " " << lengthOfLIS2(nums) << " " << lengthOfNonDecreasing(nums) << "\n";
    return 0;
}
