// 每根柱子的宽度是 1，给出高度，下雨之后一共能接多少水
// 对应原库：class050/Code03_TrappingRainWater.java
// 测试链接：https://leetcode.cn/problems/trapping-rain-water/
//
// 输入：第一行 n；第二行 n 个整数（1 <= n <= 2e4，0 <= 高度 <= 1e5）
// 输出：水的总量
// 样例输入：
// 12
// 0 1 0 2 1 0 1 3 2 1 2 1
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// 两种写法都可以提交。写法 1 容易想到，写法 2 只用 O(1) 的额外空间

// ===== 提交区1开始 =====
// 写法 1：提前算好每个位置左边的最高、右边的最高
int trap(vector<int>& h) {
    int n = h.size();
    vector<int> lmax(n), rmax(n);  // 都包括自己，这样水的高度不会是负数，不用和 0 取较大的
    lmax[0] = h[0];
    for (int i = 1; i < n; i++) lmax[i] = max(lmax[i - 1], h[i]);
    rmax[n - 1] = h[n - 1];
    for (int i = n - 2; i >= 0; i--) rmax[i] = max(rmax[i + 1], h[i]);
    int ans = 0;  // 最大 2e4 * 1e5 = 2e9，int 刚好放得下
    // 水面的高度，由两边较矮的那个决定
    for (int i = 0; i < n; i++) ans += min(lmax[i], rmax[i]) - h[i];
    return ans;
}
// ===== 提交区1结束 =====

// ===== 提交区2开始（提交时改名为 trap） =====
// 写法 2：双指针。lmax 是 l 左边的最高，rmax 是 r 右边的最高
int trap2(vector<int>& h) {
    int l = 0, r = h.size() - 1, lmax = 0, rmax = 0, ans = 0;
    while (l <= r) {
        if (lmax <= rmax) {
            // 对 l 来说，lmax 是准确的。右边真正的最高虽然还不知道，但是至少有 rmax，不会比 lmax 矮，
            // 所以较矮的一定是 lmax，l 的水现在就能算出来
            lmax = max(lmax, h[l]);
            ans += lmax - h[l++];
        } else {
            // 对称的，r 的水由 rmax 决定
            rmax = max(rmax, h[r]);
            ans += rmax - h[r--];
        }
    }
    return ans;
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    int x = trap(a), y = trap2(a);
    assert(x == y);
    cout << x << "\n";
    return 0;
}
