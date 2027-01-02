// 解方程 a * x + b * y = c，x 和 y 要是整数
// 没有解，打印 -1。有解，但是没有 x 和 y 都大于 0 的，打印两个数：x 最小的正数，y 最小的正数
// 有 x 和 y 都大于 0 的，打印五个数：这样的有几组，x 最小、y 最小、x 最大、y 最大分别是多少
// 对应原库：class140/Code01_DiophantineEquation1.java、class140/Code01_DiophantineEquation2.java
// 测试链接：https://www.luogu.com.cn/problem/P5656
//
// 输入：第一行 T，有几组数据（最多 20 万）；接着 T 行，每行 a b c（1 到 10^9）
// 输出：每组一行
// 样例输入：
// 3
// 2 11 100
// 3 18 6
// 192 608 17
// 样例输出：
// 4 6 2 39 8
// 2 1
// -1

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
    int T;
    cin >> T;
    while (T--) {
        ll a, b, c, x, y;
        cin >> a >> b >> c;
        ll g = exgcd(a, b, x, y);
        if (c % g != 0) {  // 凑出来的，一定是 g 的倍数
            cout << "-1\n";
            continue;
        }
        // x 加上 dx，y 减去 dy，a * x + b * y 不变
        ll dx = b / g, dy = a / g;
        x = x * (c / g) % dx;  // 上面凑的是 g，要凑 c，就乘 c / g
        if (x <= 0) x += dx;   // 现在 x 是最小的正数
        y = (c - a * x) / b;   // x 最小的时候，y 最大
        ll y1 = y % dy;        // y 最小的正数
        if (y1 <= 0) y1 += dy;
        if (y <= 0) {
            cout << x << " " << y1 << "\n";
        } else {
            ll k = (y - y1) / dy;  // y 从最大到最小，要减几次
            cout << k + 1 << " " << x << " " << y1 << " " << x + k * dx << " " << y << "\n";
        }
    }
    return 0;
}
