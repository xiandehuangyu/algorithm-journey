// 0 到 n 的所有数里，数字 1 一共出现几次
// 对应原库：class085/Code04_DigitCount3.java
// 测试链接：https://leetcode.cn/problems/number-of-digit-one/
//
// 输入：一个数 n
// 输出：几次
// 样例输入：
// 13
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 就是上一题里 d = 1
int countDigitOne(int n) {
    long long ans = 0;
    for (long long p = 1; p <= n; p *= 10) {
        long long left = n / p / 10, cur = n / p % 10, right = n % p;
        ans += left * p;
        if (cur > 1) ans += p;
        else if (cur == 1) ans += right + 1;
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    cout << countDigitOne(n) << "\n";
    return 0;
}
