// 把一个非负整数的数组，切成 k 段连续的子数组，每一段都不能为空。
// 让"和最大的那一段"的和尽量小，最小是多少
// 对应原库：class051/Code02_SplitArrayLargestSum.java
// 测试链接：https://leetcode.cn/problems/split-array-largest-sum/
//
// 输入：第一行 n k；第二行 n 个整数（1 <= n <= 1000，0 <= 每个数 <= 1e6，1 <= k <= min(50, n)）
// 输出：最小的"最大和"
// 样例输入：
// 5 2
// 7 2 5 10 8
// 样例输出：
// 18

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 每一段的和都不超过 limit，最少要切成几段
int parts(vector<int>& a, int limit) {
    int cnt = 1, sum = 0;
    for (int x : a) {
        // 能放就放，放不下了才开始新的一段。早早地切开没有好处，只会让后面更挤
        if (sum + x > limit) cnt++, sum = 0;
        sum += x;
    }
    return cnt;
}

int splitArray(vector<int>& nums, int k) {
    // 下界从最大的那个数开始，这样每个数都一定能单独放进一段，parts 里不用检查"一个数就超过了 limit"
    int l = *max_element(nums.begin(), nums.end());
    int r = accumulate(nums.begin(), nums.end(), 0), ans = r;  // 和最大是 1000 * 1e6 = 1e9，int 放得下
    while (l <= r) {
        int m = l + (r - l) / 2;
        // 是 <= k，不是 == k。不到 k 段时，随便把某一段再切开，和只会更小，仍然合格；又因为 k <= n，一定切得出 k 段
        if (parts(nums, m) <= k) ans = m, r = m - 1;
        else l = m + 1;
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
    cout << splitArray(a, k) << "\n";
    return 0;
}
