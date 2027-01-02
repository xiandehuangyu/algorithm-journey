// 长度是 k 的窗口，从数组最左边一格一格移动到最右边，每次输出窗口里的最大值
// 对应原库：class054/Code01_SlidingWindowMaximum.java
// 测试链接：https://leetcode.cn/problems/sliding-window-maximum/
//
// 输入：第一行 n k；第二行 n 个整数（1 <= k <= n <= 1e5，-1e4 <= 每个数 <= 1e4）
// 输出：一行 n - k + 1 个数
// 样例输入：
// 8 3
// 1 3 -1 -3 5 3 6 7
// 样例输出：
// 3 3 5 5 6 7

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> maxSlidingWindow(vector<int>& nums, int k) {
    int n = nums.size();
    // 单调队列，存下标，有效的部分是 q[h] 到 q[t - 1]。从头到尾，对应的数越来越小，所以队头就是最大值。
    // 每个下标只进一次队，数组开 n 就够
    vector<int> q(n), ans;
    int h = 0, t = 0;
    for (int i = 0; i < n; i++) {
        // 队尾不比 nums[i] 大，就没有用了：它比 i 更早离开窗口，数又不更大，以后不可能是最大值
        while (h < t && nums[q[t - 1]] <= nums[i]) t--;
        q[t++] = i;
        // 队头已经不在窗口里了，就去掉。窗口每次只移动一格，所以最多过期一个，用 if 就够
        if (q[h] <= i - k) h++;
        if (i >= k - 1) ans.push_back(nums[q[h]]);  // 前 k - 1 个数进来时，窗口还没有满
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
    vector<int> ans = maxSlidingWindow(a, k);
    for (int i = 0; i < (int)ans.size(); i++) cout << ans[i] << " \n"[i + 1 == (int)ans.size()];
    return 0;
}
