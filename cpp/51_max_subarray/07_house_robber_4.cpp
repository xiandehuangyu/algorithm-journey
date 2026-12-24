// 至少选 k 个数，不能选相邻的。选出来的数里最大的那个，最小能是多少（打家劫舍 IV）
// 对应原库：class070/Code05_HouseRobberIV.java
// 测试链接：https://leetcode.cn/problems/house-robber-iv/
//
// 输入：第一行 n k，第二行 n 个数（保证 k 不超过 (n + 1) / 2，一定选得出来）
// 输出：两种写法的答案（应该一样）
// 样例输入：
// 4 2
// 2 3 5 9
// 样例输出：
// 5 5

#include <bits/stdc++.h>
using namespace std;

// 写法 1：二分答案，用动态规划检查
// ===== 提交区1开始 =====
// 只能选不超过 limit 的数，不能相邻，最多能选几个。和打家劫舍一样，只是每个数都变成了 1 或者 0
int most(vector<int>& nums, int limit) {
    int a = 0, b = 0;
    for (int x : nums) {
        int c = max(b, a + (x <= limit));
        a = b;
        b = c;
    }
    return b;
}

int minCapability(vector<int>& nums, int k) {
    // limit 越大，能选的越多，所以可以二分：找最小的、能选够 k 个的 limit
    int l = *min_element(nums.begin(), nums.end()), r = *max_element(nums.begin(), nums.end());
    while (l < r) {
        int mid = l + (r - l) / 2;
        if (most(nums, mid) >= k) r = mid;
        else l = mid + 1;
    }
    return l;
}
// ===== 提交区1结束 =====

// 写法 2：检查的时候用贪心。提交时把 minCapability2 改名为 minCapability
// ===== 提交区2开始 =====
int most2(vector<int>& nums, int limit) {
    int cnt = 0;
    for (int i = 0; i < (int)nums.size(); i++)
        if (nums[i] <= limit) cnt++, i++;  // 能选就选，然后跳过下一个（循环自己还会加 1）
    return cnt;
}

int minCapability2(vector<int>& nums, int k) {
    int l = *min_element(nums.begin(), nums.end()), r = *max_element(nums.begin(), nums.end());
    while (l < r) {
        int mid = l + (r - l) / 2;
        if (most2(nums, mid) >= k) r = mid;
        else l = mid + 1;
    }
    return l;
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << minCapability(nums, k) << " " << minCapability2(nums, k) << "\n";
    return 0;
}
