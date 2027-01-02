// 数组不会变，多次询问下标 left 到 right（包含两端）的和
// 对应原库：class046/Code01_PrefixSumArray.java
// 测试链接：https://leetcode.cn/problems/range-sum-query-immutable/
//
// 输入：第一行 n；第二行 n 个整数；第三行询问的次数 q；接下来 q 行，每行 left right（下标从 0 开始）
// 输出：每次询问一行
// 样例输入：
// 6
// -2 0 3 -5 2 -1
// 3
// 0 2
// 2 5
// 0 5
// 样例输出：
// 1
// -1
// -3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
struct NumArray {
    vector<int> sum;  // sum[i]：前 i 个数的和。sum[0] = 0，表示一个数都没有

    NumArray(vector<int>& nums) {
        // 多开一格。有了 sum[0] = 0，从第一个数开始的区间，也能用同一个公式，不用特判
        sum.resize(nums.size() + 1);
        // 总和最多 1e4 * 1e5 = 1e9，int 够用
        for (int i = 0; i < (int)nums.size(); i++) sum[i + 1] = sum[i] + nums[i];
    }

    // 下标 0..right 一共是 right + 1 个数；下标 0..left-1 一共是 left 个数
    int sumRange(int left, int right) { return sum[right + 1] - sum[left]; }
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    NumArray s(a);
    cin >> q;
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << s.sumRange(l, r) << "\n";
    }
    return 0;
}
