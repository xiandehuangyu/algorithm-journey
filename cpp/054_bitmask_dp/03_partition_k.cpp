// 把数组分成 k 组，每个数都要用，能不能让每组的和都相等
// 对应原库：class080/Code03_PartitionToKEqualSumSubsets.java
// 测试链接：https://leetcode.cn/problems/partition-to-k-equal-sum-subsets/
//
// 输入：第一行 n k，第二行 n 个正数
// 输出：能输出 true，不能输出 false
// 样例输入：
// 7 4
// 4 3 2 3 5 2 1
// 样例输出：
// true

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区1开始 =====
// 写法 1：和拼正方形一样，4 换成 k。O(2ⁿ × n)，什么数据都不怕
bool canPartitionKSubsets(vector<int>& nums, int k) {
    int n = nums.size(), total = accumulate(nums.begin(), nums.end(), 0);
    if (total % k) return false;
    int side = total / k;
    vector<int> sum(1 << n);
    vector<bool> dp(1 << n);
    dp[0] = true;
    for (int s = 0; s < 1 << n; s++) {
        if (!dp[s]) continue;
        for (int i = 0; i < n; i++) {
            if (s >> i & 1 || sum[s] % side + nums[i] > side) continue;
            dp[s | 1 << i] = true;
            sum[s | 1 << i] = sum[s] + nums[i];
        }
    }
    return dp[(1 << n) - 1];
}
// ===== 提交区1结束 =====

// ===== 提交区2开始 =====
// 写法 2：直接试，加上剪枝。提交时把 canPartitionKSubsets2 改名为 canPartitionKSubsets
// 第 i 个数放到哪一组，g 是每组现在的和
bool put(vector<int>& a, int i, vector<int>& g, int side) {
    if (i == (int)a.size()) return true;
    for (int j = 0; j < (int)g.size(); j++) {
        if (g[j] + a[i] > side) continue;
        if (j > 0 && g[j] == g[j - 1]) continue;  // 和前一组一样多，前一组试过不行，这一组也不行
        g[j] += a[i];
        if (put(a, i + 1, g, side)) return true;
        g[j] -= a[i];
    }
    return false;
}

bool canPartitionKSubsets2(vector<int>& nums, int k) {
    int total = accumulate(nums.begin(), nums.end(), 0);
    if (total % k) return false;
    vector<int> a = nums, g(k);
    sort(a.rbegin(), a.rend());  // 大的先放，能放的地方少，不行的早点发现
    return put(a, 0, g, total / k);
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    bool ans = canPartitionKSubsets(a, k);
    assert(ans == canPartitionKSubsets2(a, k));  // 两种写法应该一样
    cout << (ans ? "true" : "false") << "\n";
    return 0;
}
