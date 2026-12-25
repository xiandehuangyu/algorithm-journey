// 一个数 x，除以 m[i] 余 r[i]，一共 n 个条件，除数两两没有公约数（除了 1）。求最小的 x，可以是 0
// 对应原库：class141/Code01_CRT.java
// 测试链接：https://www.luogu.com.cn/problem/P1495
//
// 输入：第一行 n（最大 10）；接着 n 行，每行 m r（r 比 m 小，m 最大 100000），所有的 m 乘起来不超过 10^18
// 输出：最小的 x
// 样例输入：
// 3
// 3 1
// 5 1
// 7 2
// 样例输出：
// 16

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 15;
int n;
ll m[N], r[N];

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
    cin >> n;
    ll all = 1;  // 所有的除数乘起来
    for (int i = 1; i <= n; i++) {
        cin >> m[i] >> r[i];
        all *= m[i];
    }
    ll ans = 0;
    // 每个条件，单独凑一块：除以 m[i] 余 r[i]，又是别的除数的倍数。这样几块加起来，谁也不影响谁
    for (int i = 1; i <= n; i++) {
        ll w = all / m[i], x, y;  // w：别的除数乘起来
        exgcd(w, m[i], x, y);     // x 是 w 的逆元，w * x 除以 m[i] 余 1
        x = (x % m[i] + m[i]) % m[i];
        ans = (ans + (__int128)w * x * r[i]) % all;  // 要余 r[i]，就再乘 r[i]。long long 放不下，用 __int128
    }
    cout << ans << "\n";
    return 0;
}
