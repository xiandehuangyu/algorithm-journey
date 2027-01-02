// n 根柱子排在一起，每根宽度是 1，给出高度。在柱子的范围里，能画出的最大的矩形，面积是多少
// 对应原库：class052/Code04_LargestRectangleInHistogram.java
// 测试链接：https://leetcode.cn/problems/largest-rectangle-in-histogram/
//
// 输入：第一行 n；第二行 n 个整数（1 <= n <= 1e5，0 <= 高度 <= 1e4）
// 输出：最大的面积
// 样例输入：
// 6
// 2 1 5 6 2 3
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int largestRectangleArea(vector<int>& h) {
    int n = h.size(), top_ = 0, ans = 0;  // 面积最大是 1e5 * 1e4 = 1e9，int 放得下
    vector<int> stk(n + 1);
    for (int i = 0; i <= n; i++) {  // 走到 n，是为了把栈里剩下的全部弹出来
        while (top_ && (i == n || h[stk[top_ - 1]] >= h[i])) {
            int cur = stk[--top_];
            int left = top_ ? stk[top_ - 1] : -1;
            // 以 cur 的高度为准，最多能扩展到 left + 1 .. i - 1，这一段的柱子都不比它矮。
            // 如果是因为相等被弹出的，右边其实还能继续扩展，现在算出来的偏小。没有关系：
            // 后面那根一样高的柱子，左边没有挡住，弹出时会算出正确的面积
            ans = max(ans, h[cur] * (i - left - 1));
        }
        stk[top_++] = i;
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << largestRectangleArea(a) << "\n";
    return 0;
}
