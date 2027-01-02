// n 张牌（n 是双数），从上到下是 1 到 n。洗一次：分成上下两半，先放下面一半的第 1 张，再放上面一半的第 1 张，
// 再放下面一半的第 2 张……洗 m 次以后，第 l 张是几
// 对应原库：class139/Code05_ShuffleCards.java
// 测试链接：https://www.luogu.com.cn/problem/P2054
//
// 输入：一行三个整数 n m l（n、m 最大 10^10）
// 输出：第 l 张是几
// 样例输入：
// 6 2 3
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll g = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}

// 两个 10^10 相乘，long long 放不下，所以先变成 __int128
ll mul(ll a, ll b, ll p) { return (__int128)a * b % p; }

ll power(ll a, ll b, ll p) {
    ll ans = 1 % p;
    for (; b > 0; b >>= 1) {
        if (b & 1) ans = mul(ans, a, p);
        a = mul(a, a, p);
    }
    return ans;
}

int main() {
    ll n, m, l;
    cin >> n >> m >> l;
    ll p = n + 1;
    // 洗一次，第 i 张去了第 i * 2 % p 张。洗 m 次，去了第 i * (2 的 m 次方) % p 张
    // 现在知道去了第 l 张，求 i，就是 l 除以 2 的 m 次方，也就是乘上逆元
    // p 不一定是质数，所以不能用 p - 2 次方。p 是单数，和 2 没有公约数，可以用扩展欧几里得
    ll x, y;
    exgcd(power(2, m, p), p, x, y);
    x = (x % p + p) % p;
    cout << mul(l, x, p) << "\n";
    return 0;
}
