// 区间 [left, right] 内所有数字 & 起来的结果
// 对应原库：class031/Code04_LeftToRightAnd.java
// 测试链接：https://leetcode.cn/problems/bitwise-and-of-numbers-range/
//
// 输入：left right（0 <= left <= right，int 范围）
// 输出：全部 & 起来的结果
// 样例输入：
// 5 7
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int rangeBitwiseAnd(int left, int right) {
    // 如果 left < right，那么 right 和 right-1 都在区间里。
    // right 最右边的 1，在 right-1 里一定是 0（借位借掉了），所以这一位在结果里一定是 0。
    // 例：right = 1100，right-1 = 1011，最右边的 1 那一位，一个是 1 一个是 0，& 之后是 0
    //
    // 既然这个 1 肯定留不住，就直接去掉它，right 一下子跳到更小的数，
    // 中间跳过的那些数，不会让结果再多丢掉别的位。直到 right <= left 为止。
    // 每次去掉一个 1，最多 31 次，而不是把区间里几十亿个数都 & 一遍
    while (left < right) right -= right & -right;  // 也可以写成 right &= right - 1
    return right;
}
// ===== 提交区结束 =====

int main() {
    int l, r;
    cin >> l >> r;
    cout << rangeBitwiseAnd(l, r) << "\n";
    return 0;
}
