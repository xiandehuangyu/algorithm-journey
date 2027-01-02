// 给 n 个数，从里面选几个（至少 1 个），要求最大公约数正好是 1。有几种选法？对 10^9+7 取余
// 对应原库：class099/Code04_NumberOfSubsetGcdK.java
// 测试链接：https://www.luogu.com.cn/problem/CF803F
//
// 输入：第一行 n；第二行 n 个数（n 和每个数都不超过 10^5）
// 输出：几种选法。位置不同，就算不同的选法
// 样例输入：
// 3
// 1 2 3
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;
const int V = 100000;
int cnt[V + 1];   // cnt[x]：x 出现了几次
ll pow2[V + 1];   // 2 的几次方
ll f[V + 1];      // f[d]：最大公约数正好是 d，有几种选法

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        cnt[x]++;
    }
    pow2[0] = 1;
    for (int i = 1; i <= V; i++) pow2[i] = pow2[i - 1] * 2 % MOD;
    // 从大到小算。因为算 f[d] 的时候，要用到 f[2d]、f[3d]……
    for (int d = V; d >= 1; d--) {
        int c = 0;  // 有几个数是 d 的倍数
        for (int j = d; j <= V; j += d) c += cnt[j];
        // 在这 c 个数里随便选，除了一个都不选，最大公约数一定是 d 的倍数
        f[d] = pow2[c] - 1;
        // 减掉最大公约数是 2d、3d……的，剩下的就正好是 d
        for (int j = 2 * d; j <= V; j += d) f[d] -= f[j];
        f[d] = (f[d] % MOD + MOD) % MOD;
    }
    cout << f[1] << "\n";  // 如果要问最大公约数是 k 的，就输出 f[k]
    return 0;
}
