// 求最长的子数组，里面任意两个数的差（绝对值）都不超过 limit
// 对应原库：class054/Code02_LongestSubarrayAbsoluteLimit.java
// 测试链接：https://leetcode.cn/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/
//
// 输入：第一行 n limit；第二行 n 个整数（1 <= n <= 1e5，1 <= 每个数 <= 1e9，0 <= limit <= 1e9）
// 输出：最长的长度
// 样例输入：
// 6 5
// 10 1 2 4 7 2
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int longestSubarray(vector<int>& a, int limit) {
    int n = a.size(), ans = 0;
    // 任意两个数的差都不超过 limit，就是最大值减最小值不超过 limit。用两个单调队列，分别维护
    vector<int> mx(n), mn(n);
    int h1 = 0, t1 = 0, h2 = 0, t2 = 0;
    for (int l = 0, r = 0; r < n; r++) {
        while (h1 < t1 && a[mx[t1 - 1]] <= a[r]) t1--;
        mx[t1++] = r;
        while (h2 < t2 && a[mn[t2 - 1]] >= a[r]) t2--;
        mn[t2++] = r;
        // 窗口变大，最大值减最小值只会变大，有单调性，所以能用滑动窗口：不合格，就从左边出
        while (a[mx[h1]] - a[mn[h2]] > limit) {
            // l 离开窗口。只有它正好是队头时，才需要从队列里去掉；不是队头，说明它早就被弹出了
            if (mx[h1] == l) h1++;
            if (mn[h2] == l) h2++;
            l++;
        }
        ans = max(ans, r - l + 1);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, limit;
    cin >> n >> limit;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << longestSubarray(a, limit) << "\n";
    return 0;
}
