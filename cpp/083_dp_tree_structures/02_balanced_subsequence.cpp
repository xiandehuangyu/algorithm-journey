// 选出一些数，顺序不变。选出来的任意两个，隔了几个位置，右边的就至少要大几。加起来最大是多少。至少选一个
// 对应原库：class131/Code02_MaximumBalancedSubsequence.java
// 测试链接：https://leetcode.cn/problems/maximum-balanced-subsequence-sum/
//
// 输入：第一行 n；第二行 n 个数。n 最大 10 万，数是 -10 亿到 10 亿
// 输出：最大是多少
// 样例输入：
// 4
// 3 3 5 6
// 样例输出：
// 14

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
long long maxBalancedSubsequenceSum(vector<int>& nums) {
    int n = nums.size();
    // nums[j] - nums[i] >= j - i，就是 nums[i] - i <= nums[j] - j。所以只看每个数减去它的下标
    vector<int> v(n);
    for (int i = 0; i < n; i++) v[i] = nums[i] - i;
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    int m = v.size();
    // 树状数组，下标是 nums[i] - i 第几小。一格管一段，存这一段里最大的 f。0 就是前面一个都不选
    vector<long long> t(m + 1);
    long long ans = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        int x = lower_bound(v.begin(), v.end(), nums[i] - i) - v.begin() + 1;
        long long f = 0;  // f：最后选的是第 i 个，加起来最大是多少
        for (int j = x; j > 0; j -= j & -j) f = max(f, t[j]);
        f += nums[i];
        for (int j = x; j <= m; j += j & -j) t[j] = max(t[j], f);
        ans = max(ans, f);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << maxBalancedSubsequenceSum(a) << "\n";
    return 0;
}
