// 数轴上从 startPos 走到 endPos，每步往左或者往右 1 格，正好走 k 步，有几种走法？对 10^9+7 取余
// 对应原库：class099/Code03_InverseFactorial.java（原库只算组合数，没有给题。这道题正好能用）
// 测试链接：https://leetcode.cn/problems/number-of-ways-to-reach-a-position-after-exactly-k-steps/
//
// 输入：startPos endPos k（都是 1 到 1000）
// 输出：几种走法
// 样例输入：
// 1 2 3
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
typedef long long ll;
const ll MOD = 1e9 + 7;
static const int N = 1000;  // 组合数里最大的数。换一道题，记得改。几百万也可以

ll fac[N + 1];  // fac[i]：i 的阶乘
ll inv[N + 1];  // inv[i]：i 的阶乘的逆元

ll power(ll a, ll b) {
    ll ans = 1;
    for (; b > 0; b >>= 1) {
        if (b & 1) ans = ans * a % MOD;
        a = a * a % MOD;
    }
    return ans;
}

void build() {
    fac[0] = 1;  // 0 的阶乘是 1。这样从 n 个里选 0 个，算出来也是 1
    for (int i = 1; i <= N; i++) fac[i] = fac[i - 1] * i % MOD;
    // 只用快速幂求最大的那一个，别的倒着推：
    // i 的阶乘 = (i - 1) 的阶乘 × i，所以 (i - 1) 的阶乘的逆元 = i 的阶乘的逆元 × i
    inv[N] = power(fac[N], MOD - 2);
    for (int i = N; i >= 1; i--) inv[i - 1] = inv[i] * i % MOD;
}

// 从 n 个里选 m 个，有几种选法
ll C(int n, int m) {
    if (m < 0 || m > n) return 0;
    return fac[n] * inv[m] % MOD * inv[n - m] % MOD;
}

int numberOfWays(int startPos, int endPos, int k) {
    build();
    int d = abs(startPos - endPos);
    // 走错方向 x 步，走对方向就是 x + d 步，加起来是 k，所以 x = (k - d) / 2，要正好除得尽
    if (d > k || (k - d) % 2 != 0) return 0;
    return C(k, (k - d) / 2);  // k 步里，选哪几步走错方向
}
// ===== 提交区结束 =====

// 写法 2：杨辉三角，不用逆元，只有加法。n 不超过几千，或者模数不是质数，就用它
ll c2[N + 1][N + 1];
void build2() {
    for (int i = 0; i <= N; i++) {
        c2[i][0] = 1;
        // 第 i 个选，前面选 j - 1 个；第 i 个不选，前面选 j 个
        for (int j = 1; j <= i; j++) c2[i][j] = (c2[i - 1][j - 1] + c2[i - 1][j]) % MOD;
    }
}

int main() {
    int a, b, k;
    cin >> a >> b >> k;
    cout << numberOfWays(a, b, k) << "\n";
    build2();
    for (int i = 0; i <= N; i++)  // 两种写法对一对
        for (int j = 0; j <= i; j++) assert(C(i, j) == c2[i][j]);
    return 0;
}
