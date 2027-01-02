// 数组里有正数、负数和 0，求和正好是 k 的子数组有多少个
// 对应原库：class046/Code03_NumberOfSubarraySumEqualsAim.java
// 测试链接：https://leetcode.cn/problems/subarray-sum-equals-k/
//
// 输入：第一行 n k；第二行 n 个整数（1 <= n <= 2e4，每个数在 -1000 到 1000 之间）
// 输出：个数
// 样例输入：
// 4 2
// 1 1 1 -1
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int subarraySum(vector<int>& nums, int k) {
    unordered_map<int, int> cnt;  // 每个前缀和，到现在为止出现过几次
    cnt[0] = 1;                   // 一个数都没加的时候，算 0 出现过 1 次
    int ans = 0, sum = 0;
    for (int x : nums) {
        sum += x;
        // 前面有几个前缀和等于 sum - k，就有几个以当前位置结尾、和为 k 的子数组。
        // 先用 find 查，不直接写 cnt[sum - k]：没有的时候，[] 会新建一个，白白变大
        auto it = cnt.find(sum - k);
        if (it != cnt.end()) ans += it->second;
        // 必须先查，再把自己加进去。k = 0 时，如果先加，就会查到自己，把空的子数组也算上
        cnt[sum]++;
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << subarraySum(a, k) << "\n";
    return 0;
}
