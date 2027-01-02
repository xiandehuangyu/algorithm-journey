// 能被 a 或 b 整除的数叫神奇数字，求第 n 个，答案对 1e9 + 7 取余
// 对应原库：class041/Code02_NthMagicalNumber.java
// 测试链接：https://leetcode.cn/problems/nth-magical-number/
//
// 输入：三个整数 n a b（1 <= n <= 1e9，2 <= a, b <= 4e4）
// 输出：第 n 个神奇数字，对 1e9 + 7 取余
// 样例输入：
// 5 2 4
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int nthMagicalNumber(int n, int a, int b) {
    typedef long long ll;
    ll c = (ll)a / __gcd(a, b) * b;  // 最小公倍数。能被 a 和 b 同时整除，就是能被它整除
    // 答案的上界：只看较小的那个数的倍数，第 n 个是 n * min(a, b)。加上另一个数的倍数，只会更早凑够 n 个
    // 最大 1e9 * 4e4 = 4e13，超过 int，所以要用 long long
    ll l = 1, r = (ll)n * min(a, b), ans = 0;
    while (l <= r) {
        ll m = l + (r - l) / 2;
        // 1..m 里有几个神奇数字。同时是 a 和 b 倍数的，前面两项各数了一次，要减掉一次
        if (m / a + m / b - m / c >= n) ans = m, r = m - 1;  // 够了，看看更小的行不行
        else l = m + 1;
    }
    // 只能在最后取余。二分的时候要比较大小，取余之后，大小关系就没有了
    return ans % 1000000007;
}
// ===== 提交区结束 =====

int main() {
    int n, a, b;
    cin >> n >> a >> b;
    cout << nthMagicalNumber(n, a, b) << "\n";
    return 0;
}
