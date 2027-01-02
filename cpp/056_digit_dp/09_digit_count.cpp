// a 到 b 的所有数里，0 到 9 每个数字各出现了几次
// 对应原库：class085/Code04_DigitCount2.java、class085/Code04_DigitCount1.java
// 测试链接：https://www.luogu.com.cn/problem/P2602 （整个文件直接提交）
//          https://leetcode.cn/problems/digit-count-in-range/ （会员题，只问一个数字，count 可以直接用）
//
// 输入：一行，a 和 b（最大 10¹²）
// 输出：十个数
// 样例输入：
// 1 99
// 样例输出：
// 9 20 20 20 20 20 20 20 20 20

#include <bits/stdc++.h>
using namespace std;

// 1 到 n 的所有数里，数字 d 出现几次
long long count(long long n, int d) {
    long long ans = 0;
    for (long long p = 1; p <= n; p *= 10) {  // 一位一位看：个位、十位、百位……
        // 例如 n = 30583，看百位：left = 30，cur = 5，right = 83
        long long left = n / p / 10, cur = n / p % 10, right = n % p;
        if (d == 0) left--;  // 0 不能在最前面，所以左边不能是 0
        ans += left * p;     // 左边比 n 的小，右边随便选
        if (cur > d) ans += p;                // 左边和 n 一样，这一位选 d 还是比 n 小，右边随便选
        else if (cur == d) ans += right + 1;  // 左边和 n 一样，这一位也一样，右边是 0 到 right
    }
    return ans;
}

int main() {
    long long a, b;
    cin >> a >> b;
    for (int d = 0; d <= 9; d++) cout << count(b, d) - count(a - 1, d) << " ";
    cout << "\n";
    return 0;
}
