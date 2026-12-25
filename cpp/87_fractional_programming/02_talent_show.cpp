// n 头牛，每头有重量 w 和才艺 t。挑几头，总重量不能少于 W，让：才艺的和 ÷ 重量的和，最大
// 对应原库：class138/Code02_TalentShow.java、class138/Other2.java
// 测试链接：https://www.luogu.com.cn/problem/P4377
//
// 输入：第一行 n（最大 250）W（最大 1000）；接着 n 行，每行 w（最大 100 万）t（最大 1000）。全都挑上，一定不少于 W
// 输出：最大的比值乘 1000，去掉小数
// 样例输入：
// 3 15
// 20 21
// 10 11
// 30 31
// 样例输出：
// 1066

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll NO = -1e18;  // 做不到
int n, W;
ll w[255], t[255];
ll dp[1005];  // dp[j]：总重量正好是 j，得分的和最大是多少。dp[W] 不一样，是不少于 W 的全部放在一起

// 比值乘 1000，能不能到 x？答案只要整数，所以 x 只试整数，每一步都没有误差
bool check(ll x) {
    fill(dp, dp + W + 1, NO);
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        ll c = 1000 * t[i] - x * w[i];
        // 每头牛只能挑一次，所以 j 从大到小
        for (int j = W; j >= 0; j--) {
            if (dp[j] == NO) continue;
            ll k = min<ll>(W, j + w[i]);  // 超过 W 的，都放在 W 这一格
            dp[k] = max(dp[k], dp[j] + c);
        }
    }
    return dp[W] >= 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> W;
    for (int i = 1; i <= n; i++) cin >> w[i] >> t[i];
    ll l = 0, r = 1000000;  // 才艺最大 1000，重量最小 1，再乘 1000
    while (l < r) {
        ll m = (l + r + 1) / 2;
        if (check(m)) l = m;
        else r = m - 1;
    }
    cout << l << "\n";
    return 0;
}
