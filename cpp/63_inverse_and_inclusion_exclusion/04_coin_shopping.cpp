// 4 种硬币，面值固定。买 n 次东西，每次告诉你 4 种硬币各带了几个、要付 s 元，问有几种付法
// 对应原库：class099/Code05_NumberOfBuyWay.java
// 测试链接：https://www.luogu.com.cn/problem/P1450
//
// 输入：第一行 4 个面值和 n（n <= 1000）；接下来 n 行，每行 4 个个数和 s（都不超过 10^5）
// 输出：每次一行，有几种付法
// 样例输入：
// 1 2 5 10 2
// 3 2 3 1 10
// 1000 2 2 2 900
// 样例输出：
// 4
// 27

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int S = 100000;
ll f[S + 1];  // f[j]：4 种硬币都不限个数，正好凑出 j 元，有几种办法

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int c[4], n;
    for (int& x : c) cin >> x;
    cin >> n;
    // 不限个数，和带了几个没有关系，所以只要算一次。这就是完全背包
    f[0] = 1;
    for (int x : c)
        for (int j = x; j <= S; j++) f[j] += f[j - x];
    while (n--) {
        int d[4], s;
        for (int& x : d) cin >> x;
        cin >> s;
        ll ans = 0;
        // mask 表示"故意让哪几种超过限制"。一种都不超过的 mask = 0，就是全部的办法
        for (int mask = 0; mask < 16; mask++) {
            ll rest = s;  // 可能减成很小的负数，要用 long long
            int sign = 1;
            for (int i = 0; i < 4; i++)
                if (mask >> i & 1) {
                    // 第 i 种超过了，就是至少用了 d[i] + 1 个。先付掉这些，剩下的随便付
                    rest -= (ll)c[i] * (d[i] + 1);
                    sign = -sign;  // 选了奇数种，减；选了偶数种，加
                }
            if (rest >= 0) ans += sign * f[rest];
        }
        cout << ans << "\n";
    }
    return 0;
}
