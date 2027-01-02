// 找一段最短的连续的数，只要把这一段从小到大排好，整个数组就排好了。输出这一段的长度
// 对应原库：class091/Code01_ShortestUnsortedContinuousSubarray.java
// 测试链接：https://leetcode.cn/problems/shortest-unsorted-continuous-subarray/
//
// 输入：第一行 n，第二行 n 个数
// 输出：最短的长度，本来就排好了输出 0
// 样例输入：
// 7
// 2 6 4 8 10 9 15
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int findUnsortedSubarray(vector<int>& nums) {
    int n = nums.size();
    int left = 0, right = -1;  // 要排序的是 left 到 right。先这样设，本来就排好了，长度正好是 0
    int mx = INT_MIN, mn = INT_MAX;
    // 从左往右：前面有比它大的，它的位置就不对。最后一个不对的，就是右边界
    for (int i = 0; i < n; i++) {
        if (nums[i] < mx) right = i;
        mx = max(mx, nums[i]);
    }
    // 从右往左：后面有比它小的，它的位置就不对。最后一个不对的，就是左边界
    for (int i = n - 1; i >= 0; i--) {
        if (nums[i] > mn) left = i;
        mn = min(mn, nums[i]);
    }
    return right - left + 1;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << findUnsortedSubarray(a) << "\n";
    return 0;
}
