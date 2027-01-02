// 只能被 2、3、5 整除、没有别的质因数的数，叫丑数，1 也算。从小到大，第 n 个丑数是多少
// 对应原库：class066/Code05_UglyNumberII.java
// 测试链接：https://leetcode.cn/problems/ugly-number-ii/
//
// 输入：一个整数 n（1 <= n <= 1690）
// 输出：第 n 个丑数
// 样例输入：
// 10
// 样例输出：
// 12

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int nthUglyNumber(int n) {
    vector<int> dp(n + 1);  // n 最大 1690 时，用到的数都不超过 int，最大的就是第 1690 个，2123366400。n 再大几个，就要用 long long
    dp[1] = 1;
    int i2 = 1, i3 = 1, i5 = 1;  // 下一个要乘 2、乘 3、乘 5 的，分别是第几个丑数
    for (int i = 2; i <= n; i++) {
        int a = dp[i2] * 2, b = dp[i3] * 3, c = dp[i5] * 5;
        dp[i] = min({a, b, c});
        // 三个都要判断，不能写 else。比如 6 = 3 * 2 = 2 * 3，a 和 b 都是 6，只动一个，6 就会出现两次
        if (dp[i] == a) i2++;
        if (dp[i] == b) i3++;
        if (dp[i] == c) i5++;
    }
    return dp[n];
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    cout << nthUglyNumber(n) << "\n";
    return 0;
}
