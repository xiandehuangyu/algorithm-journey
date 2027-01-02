// 判断一个整数是不是 3 的幂
// 对应原库：class031/Code02_PowerOfThree.java
// 测试链接：https://leetcode.cn/problems/power-of-three/
//
// 输入：一个整数 n（int 范围）
// 输出：是输出 1，不是输出 0
// 样例输入：
// 27
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
bool isPowerOfThree(int n) {
    // 1162261467 = 3^19，是 int 范围内最大的 3 的幂。
    // 它的质因子只有 3，所以能整除它的正整数，只有 3^0, 3^1, ..., 3^19，恰好就是所有 3 的幂。
    // 这个办法成立的前提是：3 是质数。换成 6 就不行了，比如 6^3 = 216 能被 4 整除，但 4 不是 6 的幂
    return n > 0 && 1162261467 % n == 0;
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    cout << isPowerOfThree(n) << "\n";
    return 0;
}
