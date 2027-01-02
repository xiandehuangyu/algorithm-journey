// k 行数，每行从小到大。找一个最窄的区间，每一行都至少有一个数在里面。一样窄的，选左边更小的
// 对应原库：class091/Code02_SmallestRange.java
// 测试链接：https://leetcode.cn/problems/smallest-range-covering-elements-from-k-lists/
//
// 输入：第一行 k，接下来 k 行，每行先是个数，再是这些数
// 输出：区间的左边和右边
// 样例输入：
// 3
// 3 1 5 8
// 2 4 12
// 3 7 8 10
// 样例输出：
// 4 7

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> smallestRange(vector<vector<int>>& nums) {
    int k = nums.size();
    priority_queue<array<int, 3>, vector<array<int, 3>>, greater<>> heap;  // (数, 第几行, 这一行的第几个)，小的在上面
    int mx = INT_MIN;                                                      // 每行现在选的数里，最大的
    for (int i = 0; i < k; i++) {
        heap.push({nums[i][0], i, 0});
        mx = max(mx, nums[i][0]);
    }
    int l = heap.top()[0], r = mx;
    while (true) {
        auto [x, i, j] = heap.top();  // 最小的
        heap.pop();
        if (mx - x < r - l) l = x, r = mx;
        // 想更窄，只能把最小的往后换。它这一行没有了，就不可能更窄了
        if (j + 1 == (int)nums[i].size()) return {l, r};
        heap.push({nums[i][j + 1], i, j + 1});
        mx = max(mx, nums[i][j + 1]);
    }
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    cin >> k;
    vector<vector<int>> a(k);
    for (auto& v : a) {
        int n;
        cin >> n;
        v.resize(n);
        for (int& x : v) cin >> x;
    }
    auto ans = smallestRange(a);
    cout << ans[0] << " " << ans[1] << "\n";
    return 0;
}
