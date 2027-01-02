// 求 a 的 b 次方，除以 p 的余数
// 对应原库：class098/Code01_QuickPower.java
// 测试链接：https://www.luogu.com.cn/problem/P1226
//
// 输入：一行三个整数 a、b、p（0 <= a, b < 2^31，2 <= p < 2^31）
// 输出：a^b mod p=答案
// 样例输入：
// 2 10 9
// 样例输出：
// 2^10 mod 9=7

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// 从头到尾，"ans 乘上 a 的 b 次方"一直是要求的答案，只是 b 越来越小。
// b 变成 0 的时候，a 的 0 次方是 1，ans 就是答案
ll power(ll a, ll b, ll p) {
    ll ans = 1;
    a %= p;  // 这道题的 a 不大，不写也对。a 有 10^18 的时候，不先取余，下面的 a * a 就溢出了，所以养成习惯
    for (; b > 0; b >>= 1) {
        if (b & 1) ans = ans * a % p;  // b 是奇数，先拿一个 a 出来，乘到 ans 里
        a = a * a % p;                 // 剩下的 a 两个两个合起来，个数就少了一半
    }
    return ans;
}

int main() {
    ll a, b, p;
    cin >> a >> b >> p;
    cout << a << "^" << b << " mod " << p << "=" << power(a, b, p) << "\n";
    return 0;
}
