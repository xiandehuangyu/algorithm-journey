// 二分搜索 4：寻找峰值（数组无序，也能二分！）
// 对应原库：class006/Code04_FindPeakElement.java
// 测试链接：https://leetcode.cn/problems/find-peak-element/
//
// 峰值：严格大于左右相邻的数。任意相邻两数不相等，并且认为 a[-1] = a[n] = 负无穷。
// 返回任意一个峰值的下标。
//
// 输入：第一行 n，第二行 n 个整数
// 输出：一个峰值的下标（从 0 开始）
// 样例输入：
// 7
// 1 2 1 3 5 6 4
// 样例输出：
// 5
// （下标 1 也是峰值，题目允许返回任意一个）

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int findPeakElement(vector<int>& a) {
    int n = a.size();
    if (n == 1) return 0;
    // 先单独检查两端：它们只有一个邻居，提前处理掉，
    // 后面中间的位置就一定有左右邻居，访问 a[m-1]、a[m+1] 不会越界
    if (a[0] > a[1]) return 0;
    if (a[n - 1] > a[n - 2]) return n - 1;
    // 走到这里说明：左端是上坡(↗)，右端是下坡(↘)。
    // 从上坡走到下坡，中间一定有一个顶，所以 [1, n-2] 里必有峰值
    int l = 1, r = n - 2;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m - 1] > a[m]) {
            // m 处在下坡，左端又是上坡 → 左边一定有顶
            r = m - 1;
        } else if (a[m] < a[m + 1]) {
            // m 处在上坡，右端又是下坡 → 右边一定有顶
            l = m + 1;
        } else {
            // 比左边大，也比右边大，它自己就是顶
            return m;
        }
    }
    return -1;  // 理论上走不到，写上是为了让函数一定有返回值
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << findPeakElement(a) << "\n";
    return 0;
}
