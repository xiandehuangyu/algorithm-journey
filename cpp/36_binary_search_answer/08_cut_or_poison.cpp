// 怪兽有 hp 的血。一共有 n 个回合可以行动，第 i 回合二选一：
//   刀砍：这个回合马上掉 cuts[i] 的血
//   下毒：这个回合不掉血，之后的每个回合都掉 poisons[i] 的血，所有的毒可以叠加
// n 个回合之后不能再行动，但是毒还会继续生效。最早在第几回合能杀死怪兽
// 对应原库：class051/Code07_CutOrPoison.java
// 没有测试链接（大厂笔试题）
//
// 输入：第一行 n hp；第二行 n 个整数 cuts；第三行 n 个整数 poisons（1 <= n <= 1e5，其他都在 1 到 1e9 之间）
// 输出：最早第几回合
// 样例输入：
// 3 20
// 5 5 5
// 3 1 1
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 100005;
int n, hp, cuts[N], poisons[N];

// 规定怪兽必须在第 m 回合或者之前死，能不能做到
bool ok(int m) {
    ll left = hp;
    // 总回合数一旦定下来，每个回合选刀还是选毒，就互不影响了，各自选伤害大的那个
    for (int i = 1; i <= min(n, m); i++) {
        // 第 i 回合下的毒，从第 i + 1 回合到第 m 回合生效，一共 m - i 次。
        // 最大是 1e9 * 1e9 = 1e18，long long 放得下。不能先全部加起来再比较，那样会溢出，所以边减边判断
        left -= max<ll>(cuts[i], (ll)(m - i) * poisons[i]);
        if (left <= 0) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> hp;
    for (int i = 1; i <= n; i++) cin >> cuts[i];
    for (int i = 1; i <= n; i++) cin >> poisons[i];
    // 上界：最差也可以第 1 回合下毒，之后每回合至少掉 1 点血，第 hp + 1 回合一定死
    int l = 1, r = hp + 1, ans = r;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (ok(m)) ans = m, r = m - 1;
        else l = m + 1;
    }
    cout << ans << "\n";
    return 0;
}
