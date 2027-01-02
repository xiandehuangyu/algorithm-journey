// 只用位运算实现加减乘除，不出现 + - * / %
// 对应原库：class033/BitOperationAddMinusMultiplyDivide.java 的 Solution 部分
// 测试链接：https://leetcode.cn/problems/divide-two-integers/
//
// 输入：两个整数 a b（int 范围，b 不为 0）
// 输出：四行，依次是 a+b、a-b、a*b（溢出时按 32 位绕回）、a/b（向 0 取整）
// 样例输入：
// 10 -3
// 样例输出：
// 7
// 13
// -30
// -3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====

// 加法：异或得到"不管进位的和"，与再左移一位得到"进位"。
// 两者相加才是答案，可是我们正在实现加法，不能用 +，怎么办？
// 那就把它们当成新的两个数，再做一遍，直到进位变成 0。
// 每一轮，进位的最右边至少多出一个 0，所以最多 32 轮就结束
int add(int a, int b) {
    unsigned x = a, y = b;  // 用 unsigned，负数左移、溢出都有明确的结果
    while (y != 0) {
        unsigned carry = (x & y) << 1;  // 先把进位算出来，因为下一句会改掉 x
        x ^= y;
        y = carry;
    }
    return (int)x;
}

// 相反数 = 取反加 1
int neg(int n) { return add(~n, 1); }

// 减法：加上相反数
int minus_(int a, int b) { return add(a, neg(b)); }

// 乘法：和小学的列竖式一样，只不过是二进制，每一位不是 0 就是 1。
// b 的第 i 位是 1，就把 a 左移 i 位加进答案
int multiply(int a, int b) {
    unsigned x = a, y = b;  // y 必须是无符号数：负数右移会一直补 1，永远变不成 0，死循环
    int ans = 0;
    while (y != 0) {
        if (y & 1) ans = add(ans, (int)x);
        x <<= 1;
        y >>= 1;
    }
    return ans;
}

// 除法，要求 a、b 都不是 int 最小值
int div_(int a, int b) {
    // 先都变成正数来算，最后再补符号
    int x = a < 0 ? neg(a) : a;
    int y = b < 0 ? neg(b) : b;
    int ans = 0;
    // 商也是二进制，从高位到低位，一位一位地试：
    // x 里够不够减去 y * 2^i？够的话，商的第 i 位就是 1，并且从 x 里减掉
    // i 从 30 开始，因为正整数的最高位是第 30 位（第 31 位是符号位）
    for (int i = 30; i >= 0; i = minus_(i, 1)) {
        // 为什么写 (x >> i) >= y，而不是 x >= (y << i)？
        // y 左移可能溢出，变成负数或错误的值；x 右移只会变小，绝不会溢出
        if ((x >> i) >= y) {
            ans |= 1 << i;
            x = minus_(x, y << i);  // 已经确认够减，所以这里的 y << i <= x，不会溢出
        }
    }
    // 一正一负，结果为负
    return (a < 0) != (b < 0) ? neg(ans) : ans;
}

int divide(int a, int b) {
    const int MIN = INT_MIN;
    // 为什么单独处理最小值？它的绝对值 2^31 超过了 int，变不成正数，div_ 处理不了
    if (a == MIN && b == MIN) return 1;
    if (b == MIN) return 0;  // |a| < |b|，商是 0
    if (a != MIN) return div_(a, b);
    // 以下 a 都是最小值，b 不是
    if (b == neg(1)) return INT_MAX;  // 真正的结果 2^31 装不下，题目规定返回 int 最大值
    // 先让 a 往 0 的方向挪一个 |b|，它就不是最小值了，可以正常除；
    // 少算的那一个 |b|，最后再补上：b > 0 时商少减了 1，b < 0 时商少加了 1
    a = add(a, b > 0 ? b : neg(b));
    return add(div_(a, b), b > 0 ? neg(1) : 1);
}
// ===== 提交区结束 =====

int main() {
    int a, b;
    cin >> a >> b;
    cout << add(a, b) << "\n" << minus_(a, b) << "\n" << multiply(a, b) << "\n" << divide(a, b) << "\n";
    return 0;
}
