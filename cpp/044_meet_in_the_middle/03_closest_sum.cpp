// 从 nums 里选一些数（可以一个都不选，可以全选），让它们的和最接近 goal。返回和与 goal 最少差多少
// 对应原库：class063/Code03_ClosestSubsequenceSum.java
// 测试链接：https://leetcode.cn/problems/closest-subsequence-sum/
//
// 输入：第一行 n goal；第二行 n 个数（1 <= n <= 40，-10^7 <= 每个数 <= 10^7，-10^9 <= goal <= 10^9）
// 输出：最少差多少
// 样例输入：
// 4 -5
// 7 -9 15 -2
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// a[l..r-1] 里选一些数，所有可能的和，从小到大排好
vector<int> allSums(vector<int>& a, int l, int r) {
    vector<int> s{0};  // 一个都不选
    for (int i = l; i < r; i++) {
        int k = s.size();  // 要先记下来，因为下面 s 会变长
        for (int j = 0; j < k; j++) s.push_back(s[j] + a[i]);  // 前面的每种选法，再加上 a[i]，又是一种
    }
    sort(s.begin(), s.end());
    return s;
}

int minAbsDifference(vector<int>& nums, int goal) {
    int n = nums.size(), ans = INT_MAX;
    vector<int> x = allSums(nums, 0, n / 2), y = allSums(nums, n / 2, n);
    // 从 x 里选一个，y 里选一个，让和最接近 goal。x 从最小的开始，y 从最大的开始
    int i = 0, j = (int)y.size() - 1;
    while (i < (int)x.size() && j >= 0) {
        int s = x[i] + y[j];
        ans = min(ans, abs(s - goal));
        if (s < goal) i++;  // 小了。x[i] 配的已经是剩下的里面最大的 y[j]，配别的只会更小，所以 x[i] 不用再看
        else j--;           // 大了，或者正好。同样的道理，y[j] 不用再看
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, goal;
    cin >> n >> goal;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << minAbsDifference(a, goal) << "\n";
    return 0;
}
