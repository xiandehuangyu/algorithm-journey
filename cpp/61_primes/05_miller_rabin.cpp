// 判断一个很大的数，是不是质数
// 对应原库：class097/Code02_InputLong、class097/Code02_LargeNumberIsPrime1、class097/Code02_LargeNumberIsPrime2、class097/Code02_LargeNumberIsPrime3、class097/Code02_LargeNumberIsPrime4
// （Code02_InputLong 说的是 Java 读很大的数要小心。C++ 用 cin 读进 long long 就行，不要用 double 来接）
// 测试链接：https://www.luogu.com.cn/problem/U148828
//
// 输入：第一行有几个数（最多 10000）；接下来每行一个数（最大 10^18）
// 输出：每行一个，是质数输出 Yes，不是输出 No
// 样例输入：
// 5
// 1
// 2
// 561
// 1000000007
// 1000000000000000003
// 样例输出：
// No
// Yes
// No
// Yes
// Yes

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll power(ll a, ll b, ll mod) {  // a 的 b 次方，取余 mod，就是快速幂（第 20 章）
    ll ans = 1;
    a %= mod;
    for (; b > 0; b >>= 1) {
        // 两个 10^18 的数相乘，有 10^36，long long 放不下，所以先转成 __int128
        if (b & 1) ans = (__int128)ans * a % mod;
        a = (__int128)a * a % mod;
    }
    return ans;
}

// 用 a 来检查 n。返回 true，说明露馅了，n 一定不是质数
bool caught(ll a, ll n) {
    ll u = n - 1;
    int t = 0;
    while (u % 2 == 0) u /= 2, t++;  // n - 1 = u × 2 的 t 次方
    ll x = power(a, u, n);
    // 再平方 t 次，就是 a 的 n - 1 次方。拆开来算，是为了看清楚"1 是怎么来的"
    for (int i = 0; i < t; i++) {
        ll y = (__int128)x * x % n;
        // n 是质数的话，平方以后是 1 的，只有 1 和 n - 1
        if (y == 1 && x != 1 && x != n - 1) return true;
        x = y;
    }
    return x != 1;  // n 是质数的话，a 的 n - 1 次方一定是 1
}

bool isPrime(ll n) {
    if (n < 2) return false;
    // 用这 12 个数检查，10^18 以内不会出错（别人已经验证过），不是碰运气
    for (ll p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n == p) return true;
        // 先去掉 p 的倍数：检查用的 a，不能是 n 的倍数，也顺便把偶数去掉
        if (n % p == 0) return false;
    }
    for (ll p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
        if (caught(p, n)) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        ll n;
        cin >> n;
        cout << (isPrime(n) ? "Yes" : "No") << "\n";
    }
    return 0;
}
