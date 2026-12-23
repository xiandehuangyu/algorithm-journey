// 同余原理：加、减、乘可以每一步都取余，最后的结果不变
// 对应原库：class041/Code03_SameMod.java
//
// 输入：五个整数 a b c d mod（0 <= a, b, c, d <= 1e18，1 <= mod <= 2e9）
// 输出：((a + b) * (c - d) + (a * c - b * d)) % mod 的非负结果
// 样例输入：
// 3 4 5 9 10
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll a, b, c, d, mod;
    cin >> a >> b >> c >> d >> mod;

    // 每个数先取余，后面的数就都小于 mod。mod 不超过 2e9，两个数相乘不超过 4e18，long long 装得下
    ll x = a % mod, y = b % mod, z = c % mod, w = d % mod;
    ll p = (x + y) % mod;
    // C++ 里负数取余还是负数（-7 % 3 = -1），所以减法之后要加上 mod，再取余一次
    ll q = (z - w + mod) % mod;
    ll left = p * q % mod;
    ll right = (x * z % mod - y * w % mod + mod) % mod;
    ll ans = (left + right) % mod;
    cout << ans << "\n";

    // 检查：用 128 位整数老老实实算出真正的值，最后才取余。
    // 真正的值最大约 3e36，__int128 能装到约 1.7e38（原库用的是 Java 的 BigInteger）
    __int128 A = a, B = b, C = c, D = d;
    ll real = (ll)(((A + B) * (C - D) + (A * C - B * D)) % mod);
    assert((real + mod) % mod == ans);
    return 0;
}
