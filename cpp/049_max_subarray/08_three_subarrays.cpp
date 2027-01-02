// 找出三段，每段长度都是 k，不能重叠，加起来最大。输出三段的开头，有好几种时，要字典序最小的
// 对应原库：class071/Code04_MaximumSum3UnoverlappingSubarrays.java
// 测试链接：https://leetcode.cn/problems/maximum-sum-of-3-non-overlapping-subarrays/
//
// 输入：第一行 n k，第二行 n 个正整数（保证 3 * k <= n）
// 输出：三段的开头（下标从 0 开始）
// 样例输入：
// 8 2
// 1 2 1 2 6 7 5 1
// 样例输出：
// 0 3 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> maxSumOfThreeSubarrays(vector<int>& nums, int k) {
    int n = nums.size(), c = n - k + 1;  // 长度为 k 的段，开头是 0 到 c - 1，一共 c 段
    vector<int> sum(c);                  // sum[i]：从 i 开始的那一段，和是多少
    for (int i = 0; i < k; i++) sum[0] += nums[i];
    for (int i = 1; i < c; i++) sum[i] = sum[i - 1] + nums[i + k - 1] - nums[i - 1];

    // lft[i]：开头在 0 到 i 里，和最大的那一段，开头是几。一样大时要靠左的，所以新来的必须更大才换
    vector<int> lft(c), rgt(c);
    for (int i = 1; i < c; i++) lft[i] = sum[i] > sum[lft[i - 1]] ? i : lft[i - 1];
    // rgt[i]：开头在 i 到 c - 1 里的。从右往左走，新来的更靠左，所以一样大也要换
    rgt[c - 1] = c - 1;
    for (int i = c - 2; i >= 0; i--) rgt[i] = sum[i] >= sum[rgt[i + 1]] ? i : rgt[i + 1];

    vector<int> ans;
    int best = -1;
    // 中间那一段从 i 开始，左边的最晚从 i - k 开始，右边的最早从 i + k 开始
    for (int i = k; i + k < c; i++) {
        int a = lft[i - k], b = rgt[i + k], total = sum[a] + sum[i] + sum[b];
        if (total > best) {  // 一样大时不换，因为先遇到的更靠左
            best = total;
            ans = {a, i, b};
        }
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    vector<int> ans = maxSumOfThreeSubarrays(nums, k);
    cout << ans[0] << " " << ans[1] << " " << ans[2] << "\n";
    return 0;
}
