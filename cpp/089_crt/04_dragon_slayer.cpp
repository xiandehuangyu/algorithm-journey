// n 条龙，按次序打。第 i 条有 hp[i] 点血，每次恢复 p[i] 点。一开始有 m 把剑，每条龙用哪把剑是规定好的：
// 攻击力不超过 hp[i] 的剑里，最大的那把；没有这样的剑，就用最小的那把。打死以后，这把剑没有了，得到一把新的 gift[i]
// 每条龙都正好砍 x 次，然后龙一次一次地恢复，血正好变成 0 就死了。x 最小是多少，才能打死所有的龙
// 对应原库：class141/Code04_DragonSlayer.java
// 测试链接：https://www.luogu.com.cn/problem/P4774
//
// 输入：第一行 T（最大 5），有几组数据；每组第一行 n m（最大 100000），接着四行：hp、p、gift、一开始的剑
//       hp 最大 10^12，攻击力最大 10^6，所有 p 的最小公倍数不超过 10^12
// 输出：每组一行，最小的 x。做不到，打印 -1
// 样例输入：
// 2
// 3 3
// 3 5 7
// 4 6 10
// 7 3 9
// 1 9 1000
// 3 2
// 3 5 6
// 4 8 7
// 1 1 1
// 1 1
// 样例输出：
// 59
// -1

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 100005;
int n, m;
ll hp[N], p[N], gift[N];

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

ll solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> hp[i];
    for (int i = 1; i <= n; i++) cin >> p[i];
    for (int i = 1; i <= n; i++) cin >> gift[i];
    multiset<ll> s;
    for (int i = 1; i <= m; i++) {
        ll v;
        cin >> v;
        s.insert(v);
    }
    ll x = 0, step = 1;  // 前面的龙都能打死的次数，正好是 x、x + step、x + 2 * step……
    ll need = 0;         // 每条龙的血，都要砍到 0 或者负数，最少砍几次
    for (int i = 1; i <= n; i++) {
        auto it = s.upper_bound(hp[i]);  // 第一把比 hp[i] 大的，前面一把就是要用的
        if (it != s.begin()) it--;       // 前面没有了，就用最小的
        ll b = *it;
        s.erase(it);
        s.insert(gift[i]);
        need = max(need, (hp[i] + b - 1) / b);
        // 砍 x 次，多砍掉的 b * x - hp[i]，要是 p[i] 的倍数
        // x 换成 x + step * t，整理一下：(b * step) * t + p[i] * k = hp[i] - b * x
        ll t, k;
        ll g = exgcd(b * step, p[i], t, k), c = hp[i] - b * x;
        if (c % g != 0) return -1;
        ll d = p[i] / g;
        t = (__int128)t * (c / g) % d;
        if (t < 0) t += d;
        x += step * t;
        step *= d;
    }
    // 砍的次数不够，就再加几个 step
    if (x < need) x += (need - x + step - 1) / step * step;
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) cout << solve() << "\n";
    return 0;
}
