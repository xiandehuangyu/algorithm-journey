// n 条竖线，第 i 条的高度是 h[i]。选两条，和地面组成一个容器，最多能装多少水
// 对应原库：class050/Code05_ContainerWithMostWater.java
// 测试链接：https://leetcode.cn/problems/container-with-most-water/
//
// 输入：第一行 n；第二行 n 个整数（2 <= n <= 1e5，0 <= 高度 <= 1e4）
// 输出：最多的水
// 样例输入：
// 9
// 1 8 6 2 5 4 8 3 7
// 样例输出：
// 49

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxArea(vector<int>& h) {
    int ans = 0;  // 最大 1e5 * 1e4 = 1e9，int 够用
    for (int l = 0, r = (int)h.size() - 1; l < r;) {
        ans = max(ans, min(h[l], h[r]) * (r - l));
        // 丢掉较矮的那条。它和里面的任何一条组合，宽度都更小，高度又不可能超过它自己，
        // 所以不会比刚才算的更大，以后都不用再考虑它了。一样高时，丢掉哪一条都行
        if (h[l] <= h[r]) l++;
        else r--;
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
    cout << maxArea(a) << "\n";
    return 0;
}
