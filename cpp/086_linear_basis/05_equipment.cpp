// n 件装备，每件有 m 个属性。已经买了的几件，各乘一个数再加起来，能凑出来的，就不用买了
// 要买得最多，最多的里面要最便宜的。买几件，花多少钱？
// 对应原库：class137/Code01_BuyEquipment.java
// 测试链接：https://www.luogu.com.cn/problem/P3265
//
// 输入：第一行 n m（最大 500）；接着 n 行，每行 m 个属性，是 0～1000 的整数；最后一行 n 个价格
// 输出：买几件，花多少钱
// 样例输入：
// 3 3
// 1 2 3
// 3 4 5
// 2 3 4
// 1 1 2
// 样例输出：
// 2 2

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll P = 2147483647;  // 一个很大的质数
int n, m;
ll a[505][505];  // a[i][j]：第 i 件的第 j 个属性
ll c[505];       // 价格
int w[505];      // w[j]：留下来的装备里，第一个不是 0 的属性是第 j 个的，是哪一件。0 是还没有

ll power(ll x, ll y) {
    ll res = 1;
    for (; y; y >>= 1, x = x * x % P)
        if (y & 1) res = res * x % P;
    return res;
}

// 小数有误差，分不清是不是 0。所以每一步都取余一个很大的质数，全用整数算
bool add(int i) {
    for (int j = 1; j <= m; j++) {
        if (!a[i][j]) continue;
        if (!w[j]) {
            w[j] = i;
            ll v = power(a[i][j], P - 2);  // 整行除以 a[i][j]，这个数变成 1，后面的就好减了
            for (int k = j; k <= m; k++) a[i][k] = a[i][k] * v % P;
            return true;
        }
        ll t = P - a[i][j];  // 减去 a[i][j] 倍，写成加上 P - a[i][j] 倍，就不会有负数
        for (int k = j; k <= m; k++) a[i][k] = (a[i][k] + t * a[w[j]][k]) % P;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) cin >> a[i][j];
    vector<int> id(n);
    for (int i = 1; i <= n; i++) {
        cin >> c[i];
        id[i - 1] = i;
    }
    sort(id.begin(), id.end(), [](int x, int y) { return c[x] < c[y]; });  // 便宜的在前面
    int cnt = 0;
    ll sum = 0;
    for (int i : id)
        if (add(i)) {
            cnt++;
            sum += c[i];
        }
    cout << cnt << " " << sum << "\n";
    return 0;
}
