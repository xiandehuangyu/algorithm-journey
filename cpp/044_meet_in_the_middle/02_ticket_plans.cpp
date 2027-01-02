// 有 n 场比赛，每场票价不同，一共有 m 块钱。总票价不超过 m 的买法有多少种（一张不买也算一种）
// 对应原库：class063/Code02_SnacksWaysBuyTickets.java
// 测试链接：https://www.luogu.com.cn/problem/P4799 （整个文件直接提交）
//
// 输入：第一行 n m；第二行 n 个票价（1 <= n <= 40，1 <= m <= 10^18，票价不超过 10^16）
// 输出：有多少种买法
// 样例输入：
// 5 1000
// 100 1500 500 500 1000
// 样例输出：
// 8

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int n;
ll m, a[45];

// 考虑 a[i..r-1] 每场买还是不买，前面已经花了 sum，把最后所有可能的总价放进 res
void expand(int i, int r, ll sum, vector<ll>& res) {
    if (sum > m) return;  // 已经超了，后面只会更多
    if (i == r) {
        res.push_back(sum);
        return;
    }
    expand(i + 1, r, sum, res);
    expand(i + 1, r, sum + a[i], res);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i];
    // 40 场一起展开是 2^40 种，做不完；分成两半，每半最多 2^20 种，都能列出来
    vector<ll> x, y;
    expand(0, n / 2, 0, x);
    expand(n / 2, n, 0, y);
    sort(x.begin(), x.end());
    sort(y.begin(), y.end());
    // 左边花了 s，右边最多还能花 m - s。s 越来越大，右边能选的只会越来越少，所以 j 只往回走
    ll ans = 0;  // 最多 2^40，int 放不下
    int j = y.size();
    for (ll s : x) {
        while (j > 0 && y[j - 1] > m - s) j--;
        ans += j;
    }
    cout << ans << "\n";
    return 0;
}
