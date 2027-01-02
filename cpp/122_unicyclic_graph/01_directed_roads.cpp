// n 个城镇，n 条路，第 i 条路连着 i 和 a[i]。给每条路定一个方向，不能有几条路首尾相接，绕成一圈。
// 有几种定法？打印除以 10^9 + 7 的余数
// 对应原库：class199/Code01_DirectedRoads1.java、class199/Code01_DirectedRoads2.java
// 对应原库：class199/FollowUp1.java、class199/FollowUp2.java
// 测试链接：https://www.luogu.com.cn/problem/CF711D
//
// 输入：第一行 n（最大 20 万）；第二行 n 个数，a[1]～a[n]，a[i] 不会是 i
// 输出：一个数
// 样例输入：
// 5
// 2 4 2 5 3
// 样例输出：
// 28

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 200005, MOD = 1e9 + 7;

int n, a[N];
int from[N], id[N], tim;  // from[u]：第一次走到 u，是从几号出发的；id[u]：是第几个走到的
ll pw[N];                 // 2 的几次方

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    pw[0] = 1;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pw[i] = pw[i - 1] * 2 % MOD;
    }
    ll ans = 1;
    int rest = n;  // 不在环上的路，还有几条
    for (int i = 1; i <= n; i++) {
        // 每个点只有一条路往外走。从 i 出发，一直走，走到一个走过的点为止
        int u = i;
        while (!from[u]) {
            from[u] = i;
            id[u] = ++tim;
            u = a[u];
        }
        if (from[u] != i) continue;             // 走进了以前走过的地方，没有新的环
        int len = tim - id[u] + 1;              // u 是这一趟走过的，又回来了：从 u 往后走过的，就是一个环
        ans = ans * (pw[len] - 2 + MOD) % MOD;  // 每条路 2 种，只有全都朝一个方向转的那 2 种不行
        rest -= len;
    }
    cout << ans * pw[rest] % MOD << "\n";  // 不在环上的路，怎么定都绕不成一圈
    return 0;
}
