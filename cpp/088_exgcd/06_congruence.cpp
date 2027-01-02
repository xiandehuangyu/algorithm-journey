// a × x 除以 b 余 1，求最小的正整数 x。保证有答案
// 对应原库：class139/Code04_CongruenceEquation.java、class139/Exgcd.java
// 测试链接：https://www.luogu.com.cn/problem/P1082
//
// 输入：一行两个整数 a b（2 到 2 × 10^9）
// 输出：x
// 样例输入：
// 3 10
// 样例输出：
// 7

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// 返回最大公约数 g，同时求出一组 x、y，让 a * x + b * y = g
ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {  // a * 1 + 0 * 0 = a
        x = 1;
        y = 0;
        return a;
    }
    // 下一层求出来的是：b * p + (a % b) * q = g。把 a % b 换成 a - (a / b) * b，整理一下：
    // a * q + b * (p - (a / b) * q) = g。所以这一层的 x 是 q，y 是 p - (a / b) * q
    // 把 y 和 x 换过来传进去，p 就放在 y 里，q 就放在 x 里
    ll g = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}

int main() {
    ll a, b, x, y;
    cin >> a >> b;
    // a * x 除以 b 余 1，就是 a * x 减去 b 的几倍，等于 1，也就是 a * x + b * y = 1
    exgcd(a, b, x, y);
    cout << (x % b + b) % b << "\n";  // x 可能是负数。加减 b 的几倍，余数不变
    return 0;
}
