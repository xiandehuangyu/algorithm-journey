// 判断一个整数是不是回文数，不能转成字符串。负数不是
// 对应原库：class043/Code03_IsPalindrome.java
// 测试链接：https://leetcode.cn/problems/palindrome-number/
//
// 输入：一个整数 x（int 范围）
// 输出：是输出 1，不是输出 0
// 样例输入：
// 52725
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

// 写法 1：每次比较最高位和最低位，一样就把两头都去掉
// ===== 提交区1开始 =====
bool isPalindrome(int x) {
    if (x < 0) return false;
    int offset = 1;  // 和 x 位数相同的 1000……，用来取最高位
    // 不能写成 while (offset * 10 <= x)：x 是 20 亿时，offset 会到 10 亿，再乘 10 就溢出了。换成除法就没事
    while (x / offset >= 10) offset *= 10;
    while (x) {
        if (x / offset != x % 10) return false;
        x = x % offset / 10;  // % offset 去掉最高位，/ 10 去掉最低位
        offset /= 100;        // 少了两位
    }
    return true;
}
// ===== 提交区1结束 =====

// 写法 2：把后一半反过来，和前一半比较
// 提交时改名为 isPalindrome
// ===== 提交区2开始 =====
bool isPalindrome2(int x) {
    // 末尾是 0 的数（0 自己除外）一定不是，因为开头不可能是 0。
    // 必须单独排除：比如 10，反过来是 01，也就是 1，会被下面误判成"是"
    if (x < 0 || (x && x % 10 == 0)) return false;
    int rev = 0;
    // 为什么只反一半？全部反过来可能超过 int
    while (x > rev) rev = rev * 10 + x % 10, x /= 10;
    return x == rev || x == rev / 10;  // 位数是奇数时，中间那一位在 rev 里，用 / 10 去掉
}
// ===== 提交区2结束 =====

int main() {
    int x;
    cin >> x;
    cout << isPalindrome(x) << "\n";
    if (isPalindrome(x) != isPalindrome2(x)) cout << "两种写法结果不同，出错了\n";
    return 0;
}
