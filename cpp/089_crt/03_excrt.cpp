// 一个数 x，除以 m[i] 余 r[i]，一共 n 个条件，除数可能有公约数。求最小的 x，可以是 0
// 对应原库：class141/Code02_EXCRT.java
// 测试链接：https://www.luogu.com.cn/problem/P4777
//
// 输入：第一行 n（最大 100000）；接着 n 行，每行 m r（最大 10^12），所有 m 的最小公倍数不超过 10^18
// 输出：最小的 x。这道题保证有答案，没有答案的话，这个程序会打印 -1
// 样例输入：
// 3
// 11 6
// 25 9
// 33 17
// 样例输出：
// 809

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    ll x = 0, step = 1;  // 前面的条件都对的数，正好是 x、x + step、x + 2 * step……
    for (int i = 1; i <= n; i++) {
        ll m, r, t, k;
        cin >> m >> r;
        // 跳 t 次，到了 x + step * t，除以 m 要余 r，就是 step * t + m * k = r - x
        ll g = exgcd(step, m, t, k), c = r - x;
        if (c % g != 0) {
            cout << "-1\n";
            return 0;
        }
        ll d = m / g;                   // t 每次加减 d，还是答案
        t = (__int128)t * (c / g) % d;  // 乘起来，long long 放不下
        if (t < 0) t += d;              // 最少跳几次，可以是 0 次
        x += step * t;
        step *= d;  // 新的 step，是前面所有除数的最小公倍数
    }
    cout << x << "\n";
    return 0;
}
