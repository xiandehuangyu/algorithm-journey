// 一个圈长 L，两只青蛙从 x 和 y 出发，往同一个方向跳，每次分别跳 m 和 n，同时起跳，同时落地
// 跳几次以后，会落在同一个地方
// 对应原库：class140/Code02_FrogsMeeting.java
// 测试链接：https://www.luogu.com.cn/problem/P1516
//
// 输入：一行五个整数 x y m n L（x、y、m、n 最大 2 × 10^9，x 和 y 不一样，L 最大 2.1 × 10^9）
// 输出：最少跳几次。永远碰不到，打印 Impossible
// 样例输入：
// 1 2 3 4 5
// 样例输出：
// 4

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
    ll x, y, m, n, L;
    cin >> x >> y >> m >> n >> L;
    // 第一只每次跳得少，就把两只换一下，让 a 不是负数。exgcd 里放了负数，最大公约数可能也是负数，后面就乱了
    if (m < n) {
        swap(m, n);
        swap(x, y);
    }
    // 跳 t 次，第一只多跳了 a * t，正好多了 c，再加几圈：a * t = c + L 的几倍
    ll a = m - n, c = y - x, t, k;
    ll g = exgcd(a, L, t, k);
    if (c % g != 0) {
        cout << "Impossible\n";
        return 0;
    }
    ll d = L / g;         // t 每次加减 d，还是答案
    t = t * (c / g) % d;  // 上面凑的是 g，要凑 c，就乘 c / g
    if (t <= 0) t += d;
    cout << t << "\n";
    return 0;
}
