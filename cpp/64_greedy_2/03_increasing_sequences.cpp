// 一个从小到大排好的数组（有重复），能不能分成几个严格递增的序列，每个长度都不小于 k，每个数都要用上
// 对应原库：class092/Code05_DivideArrayIncreasingSequences.java
// 测试链接：https://leetcode.cn/problems/divide-array-into-increasing-sequences/ （会员题）
//
// 输入：第一行 n k，第二行 n 个数，从小到大
// 输出：能输出 true，不能输出 false
// 样例输入：
// 7 3
// 1 2 2 3 3 4 4
// 样例输出：
// true

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
bool canDivideIntoSubsequences(vector<int>& nums, int k) {
    int n = nums.size();
    int mx = 0;  // 出现最多的数，出现了几次
    for (int i = 0, cnt = 0; i < n; i++) {
        cnt = i > 0 && nums[i] == nums[i - 1] ? cnt + 1 : 1;
        mx = max(mx, cnt);
    }
    // 一样的数不能在同一个序列里，所以至少要 mx 个序列。
    // 就分成 mx 个，像发牌一样一人一张轮着发：一样的数不会发给同一个人，
    // 每个人拿到的张数最多差 1，最少的是 n / mx 张
    return n / mx >= k;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << (canDivideIntoSubsequences(a, k) ? "true" : "false") << "\n";
    return 0;
}
