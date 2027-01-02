// 判断一个整数是不是 2 的幂
// 对应原库：class031/Code01_PowerOfTwo.java
// 测试链接：https://leetcode.cn/problems/power-of-two/
//
// 输入：一个整数 n（int 范围）
// 输出：是输出 1，不是输出 0
// 样例输入：
// 16
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
bool isPowerOfTwo(int n) {
    // 2 的幂的二进制只有一个 1：1, 10, 100, 1000 ……
    // n & -n 取出最右边的 1。如果取出来的就是 n 自己，说明 n 只有这一个 1。
    // n > 0 必须写在前面：0 和负数都不是 2 的幂；
    // 而且 && 有短路，n 是 int 最小值时，后面的 -n 就不会执行，避免了溢出
    return n > 0 && (n & -n) == n;
}
// ===== 提交区结束 =====
// (n & -n) 外面的括号不能省：== 的优先级比 & 高，不加括号会变成 n & (-n == n)

int main() {
    int n;
    cin >> n;
    cout << isPowerOfTwo(n) << "\n";
    return 0;
}
