// n 个小三角形，每个多重，不知道，只知道是正整数。称了 n + 1 次，每次称其中的几个，正好有一次称错了
// 假设第 i 次错了，不看它，剩下的 n 次能算出每个多重，都是正整数，最重的只有一个，就叫说得通
// 正好有一种假设说得通，就打印最重的是第几个，否则打印 illegal
// 对应原库：class133/Code04_FindMaxWeighing.java、class133/Code04_FindMaxWeighing2.java
// 测试链接：https://www.luogu.com.cn/problem/P5027
//
// 输入：第一行 n；接着 n + 1 行，每行先是 k，再是 k 个编号，最后是总重量
// 输出：最重的是第几个，或者 illegal
// 样例输入：
// 2
// 1 1 2
// 2 1 2 5
// 2 1 2 1
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll P = 2147483647;  // 这是质数，而且不比任何 int 小，重量取余以后不会变
int n;
int d[105][105];  // d[i][j]：第 i 次有没有称第 j 个。第 n + 1 列：总重量
ll a[105][105];

ll power(ll x, ll y) {
    ll res = 1;
    for (; y; y >>= 1, x = x * x % P)
        if (y & 1) res = res * x % P;
    return res;
}

// 不看第 k 次。说得通，返回最重的是第几个，不然返回 0
int solve(int k) {
    for (int i = 1, t = 0; i <= n + 1; i++) {
        if (i == k) continue;
        t++;
        for (int j = 1; j <= n + 1; j++) a[t][j] = d[i][j];
    }
    // 小数有误差，分不清是不是 0、是不是整数。所以每一步都取余一个很大的质数，全用整数算
    for (int c = 1; c <= n; c++) {
        int p = c;
        while (p <= n && !a[p][c]) p++;
        if (p > n) return 0;  // 有一个的重量定不下来
        swap(a[p], a[c]);
        ll v = power(a[c][c], P - 2);
        for (int j = c; j <= n + 1; j++) a[c][j] = a[c][j] * v % P;
        for (int i = 1; i <= n; i++) {
            if (i == c || !a[i][c]) continue;
            ll t = P - a[i][c];
            for (int j = c; j <= n + 1; j++) a[i][j] = (a[i][j] + t * a[c][j]) % P;
        }
    }
    // 真正的答案如果是正整数，取余以后就是它自己。如果是小数或者负数，代回去就对不上
    for (int i = 1; i <= n + 1; i++) {
        if (i == k) continue;
        ll sum = 0;
        for (int j = 1; j <= n; j++)
            if (d[i][j]) sum += a[j][n + 1];
        if (sum != d[i][n + 1]) return 0;
    }
    int best = 1, cnt = 0;
    for (int j = 1; j <= n; j++) {
        if (a[j][n + 1] <= 0) return 0;  // 不是正的
        if (a[j][n + 1] > a[best][n + 1]) best = j;
    }
    for (int j = 1; j <= n; j++) cnt += a[j][n + 1] == a[best][n + 1];
    return cnt == 1 ? best : 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n + 1; i++) {
        int k, x;
        cin >> k;
        while (k--) {
            cin >> x;
            d[i][x] = 1;
        }
        cin >> d[i][n + 1];
    }
    int ans = 0, cnt = 0;
    for (int k = 1; k <= n + 1; k++) {
        int x = solve(k);
        if (x) {
            ans = x;
            cnt++;
        }
    }
    if (cnt == 1) cout << ans << "\n";
    else cout << "illegal\n";
    return 0;
}
