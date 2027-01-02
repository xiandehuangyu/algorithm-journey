// 随机选择算法：不排序，O(n) 找出第 k 大的数
// 对应原库：class024/RandomizedSelect.java
// 测试链接：https://leetcode.cn/problems/kth-largest-element-in-an-array/
//
// 输入：第一行 n k，第二行 n 个整数
// 输出：第 k 大的数（重复的数也各算一个）
// 样例输入：
// 6 2
// 3 2 1 5 6 4
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
mt19937 rng{(unsigned)time(nullptr)};
int first_, last_;

// 和快排的荷兰国旗划分一模一样
void split3(vector<int>& a, int l, int r, int x) {
    first_ = l, last_ = r;
    for (int i = l; i <= last_;) {
        if (a[i] == x) i++;
        else if (a[i] < x) swap(a[first_++], a[i++]);
        else swap(a[i], a[last_--]);
    }
}

int findKthLargest(vector<int>& a, int k) {
    // 第 k 大，就是排好序之后下标为 n-k 的那个数
    // 例：n=6，第 1 大在下标 5，第 2 大在下标 4
    int target = (int)a.size() - k;
    int l = 0, r = (int)a.size() - 1;
    while (l <= r) {
        split3(a, l, r, a[l + rng() % (r - l + 1)]);
        // 划分之后，a[first_..last_] 已经在最终位置上了。
        // 快排左右两边都要继续，而这里 target 只会落在一边，另一边直接不管。
        // 这就是从 O(n log n) 变成 O(n) 的原因：n + n/2 + n/4 + ... ≈ 2n
        if (target < first_) r = first_ - 1;
        else if (target > last_) l = last_ + 1;
        else return a[target];
        // 这里不用像快排那样把 first_、last_ 另存：没有递归，不会被覆盖
    }
    return -1;  // 走不到
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << findKthLargest(a, k) << "\n";
    // 竞赛里可以直接用标准库，期望也是 O(n)：
    //   nth_element(a.begin(), a.begin() + (n - k), a.end());
    //   答案就是 a[n - k]
    return 0;
}
