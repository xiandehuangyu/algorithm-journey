// 所有的子序列（包括空的）都求一个和，第 k 大的是多少。数可能是负数，一样大的算多个
// 对应原库：class073/Code07_FindKthSum.java
// 测试链接：https://leetcode.cn/problems/find-the-k-sum-of-an-array/
//
// 输入：第一行 n k（保证 k 不超过 2 的 n 次方），第二行 n 个数
// 输出：第 k 大的和
// 样例输入：
// 3 5
// 2 4 -2
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
long long kSum(vector<int>& nums, int k) {
    // 最大的和，就是所有正数加起来。从它出发，去掉一个正数，或者加上一个负数，都是减去它的绝对值。
    // 所以第 k 大 = 最大的 - 绝对值数组里第 k 小的子序列和
    long long best = 0;
    for (int& x : nums) {
        if (x > 0) best += x;
        x = abs(x);
    }
    sort(nums.begin(), nums.end());
    if (k == 1) return best;
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> heap;
    heap.push({nums[0], 0});
    for (int i = 2; i < k; i++) {  // 空的是第 1 小，堆顶是第 2 小。再弹出 k - 2 个，堆顶就是第 k 小
        auto [sum, r] = heap.top();
        heap.pop();
        if (r + 1 < (int)nums.size()) {
            heap.push({sum + nums[r + 1], r + 1});
            heap.push({sum - nums[r] + nums[r + 1], r + 1});
        }
    }
    return best - heap.top().first;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << kSum(nums, k) << "\n";
    return 0;
}
