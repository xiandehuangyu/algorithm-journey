// 不用任何判断和比较，返回两个数中较大的
// 对应原库：class030/Code02_GetMaxWithoutJudge.java
// 测试链接：https://www.nowcoder.com/practice/d2707eaf98124f1e8f1d9c18ad487f76
//
// 输入：两个整数 a b（int 范围）
// 输出：较大的那个
// 样例输入：
// -2147483648 2147483647
// 样例输出：
// 2147483647

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====

// n 只能是 0 或 1，把 0 变 1、1 变 0
int flip(int n) { return n ^ 1; }

// 非负返回 1，负数返回 0
// 最高位是符号位，转成 unsigned 右移 31 位，得到的就是符号位（负数是 1），再翻转一下
int sign(int n) { return flip((unsigned)n >> 31); }

int getMax(int a, int b) {
    // 最直接的想法：看 a - b 的符号。但 a、b 一正一负时，a - b 可能溢出，符号就不可信了。
    // 用 unsigned 减，溢出时会正常绕回来，不会触发 C++ 有符号溢出的未定义行为
    int c = (int)((unsigned)a - (unsigned)b);
    int sa = sign(a), sb = sign(b), sc = sign(c);
    // 分两种情况，用 0/1 相乘来代替 if：
    // 符号不同：谁非负谁大，不看 c（此时 c 可能溢出）
    // 符号相同：a - b 不可能溢出，看 c 的符号
    int diff = sa ^ sb;      // 符号不同是 1，相同是 0
    int same = flip(diff);
    int returnA = diff * sa + same * sc;  // diff 和 same 恰好一个是 1，一个是 0，相当于二选一
    int returnB = flip(returnA);
    return a * returnA + b * returnB;     // 同样是二选一
}
// ===== 提交区结束 =====

int main() {
    int a, b;
    cin >> a >> b;
    cout << getMax(a, b) << "\n";
    return 0;
}
