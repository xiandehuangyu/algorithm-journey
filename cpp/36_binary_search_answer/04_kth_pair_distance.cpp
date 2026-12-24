// 数组里任选两个数，它们的差（绝对值）叫作这一对的距离。求所有的对里，第 k 小的距离
// 对应原库：class051/Code04_FindKthSmallestPairDistance.java
// 测试链接：https://leetcode.cn/problems/find-k-th-smallest-pair-distance/
//
// 输入：第一行 n k；第二行 n 个整数（2 <= n <= 1e4，0 <= 每个数 <= 1e6，1 <= k <= n(n-1)/2）
// 输出：第 k 小的距离
// 样例输入：
// 3 1
// 1 3 1
// 样例输出：
// 0

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 排好序的数组里，距离不超过 d 的有几对
int countPairs(vector<int>& a, int d) {
    int cnt = 0;  // 最多 1e4 * 1e4 / 2 = 5e7 对，int 放得下
    // 滑动窗口：右边是 r，左边 l 最远能到哪里。l 到 r - 1 都能和 r 配对，一共 r - l 对
    for (int l = 0, r = 0; r < (int)a.size(); r++) {
        while (a[r] - a[l] > d) l++;
        cnt += r - l;
    }
    return cnt;
}

int smallestDistancePair(vector<int>& nums, int k) {
    // 问的是两个数的差，和它们原来的位置没有关系，所以可以排序
    sort(nums.begin(), nums.end());
    int l = 0, r = nums.back() - nums[0], ans = r;
    while (l <= r) {
        int m = l + (r - l) / 2;
        // 找最小的 m，使得距离 <= m 的至少有 k 对。这个 m 一定是某一对真实的距离：
        // 否则，距离 <= m - 1 的也有同样多对，m 就不是最小的了
        if (countPairs(nums, m) >= k) ans = m, r = m - 1;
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
    cout << smallestDistancePair(a, k) << "\n";
    return 0;
}
