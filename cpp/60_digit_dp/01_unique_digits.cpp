// 0 到 10ⁿ - 1 里，每一位数字都不一样的，有几个
// 对应原库：class084/Code01_CountNumbersWithUniqueDigits.java
// 测试链接：https://leetcode.cn/problems/count-numbers-with-unique-digits/
//
// 输入：一个数 n（最大 8）
// 输出：有几个
// 样例输入：
// 2
// 样例输出：
// 91

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int countNumbersWithUniqueDigits(int n) {
    int ans = 1;  // 只有 0
    int now = 9;  // 正好 len 位的，有几个。1 位的是 1 到 9
    for (int len = 1; len <= n; len++) {
        ans += now;
        now *= 10 - len;  // 再加一位：已经用了 len 个数字，还能选 10 - len 个
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    cout << countNumbersWithUniqueDigits(n) << "\n";
    return 0;
}
