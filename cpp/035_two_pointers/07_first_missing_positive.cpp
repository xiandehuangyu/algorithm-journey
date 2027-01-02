// 没有排序的数组，找出没有出现的最小的正整数。要求时间 O(n)，额外空间 O(1)
// 对应原库：class050/Code07_FirstMissingPositive.java
// 测试链接：https://leetcode.cn/problems/first-missing-positive/
//
// 输入：第一行 n；第二行 n 个整数（1 <= n <= 1e5，每个数是任意的 int）
// 输出：没有出现的最小的正整数
// 样例输入：
// 4
// 3 4 -1 1
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int firstMissingPositive(vector<int>& a) {
    // 目标：下标 i 上放 i + 1。
    // l 的左边都已经放好了，也就是 1..l 都有了。
    // r 是最好的期望：如果剩下的数全都有用，最多能收集齐 1..r。下标 r 和它右边的，都是没用的数
    int l = 0, r = a.size();
    while (l < r) {
        int x = a[l];
        if (x == l + 1) {
            l++;  // 正好就是需要的
        } else if (x <= l || x > r || a[x - 1] == x) {
            // 没用的数，有三种：太小了（1..l 已经有了）；太大了，超过了期望；该放的位置上已经有一个 x 了，重复。
            // 扔到最右边。少了一个位置，期望也减 1。
            // 顺序不能换：先保证 x 在 l + 1 到 r 之间，a[x - 1] 才不会越界
            swap(a[l], a[--r]);
        } else {
            swap(a[l], a[x - 1]);  // 有用，但是不该放在这里，送到它该去的位置。l 不动，继续看换过来的数
        }
    }
    return l + 1;  // 1..l 都有了，缺的就是 l + 1
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << firstMissingPositive(a) << "\n";
    return 0;
}
