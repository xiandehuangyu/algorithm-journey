// n 根柱子紧挨着站成一排，底是齐的，第 i 根由 h[i] 个格子叠起来
// 往格子里放 k 个一样的东西：同一列不能有两个。同一行也不能有两个，
// 但是中间断开了，就不算同一行。求有几种放法
// 对应原库：class151/Code05_Periodni.java
// 测试链接：https://www.luogu.com.cn/problem/P6453
//
// 输入：第一行 n k（最大 500）。第二行 n 个数，每根多高（最大 10^6）
// 输出：有几种放法，对 10^9 + 7 取余
// 样例输入：
// 3 3
// 2 1 3
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 505;
const int H = 1000005;
const long long MOD = 1000000007;

int n, k, h[N];
int ls[N], rs[N], st[N], top;
int sz[N];           // 以 i 为头的这棵树，管几列
int f[N][N];         // f[i][j]：i 管的这一块（只看比父亲高的部分），放 j 个，有几种放法
int fac[H], inv[H];  // 阶乘，阶乘的逆元

long long power(long long a, long long b) {
    long long ans = 1;
    for (; b; b >>= 1, a = a * a % MOD)
        if (b & 1) ans = ans * a % MOD;
    return ans;
}

long long C(int a, int b) {
    if (b > a) return 0;
    return (long long)fac[a] * inv[b] % MOD * inv[a - b] % MOD;
}

// 算 i 管的这一块。low：父亲有多高，它下面的归父亲管
void dfs(int i, int low) {
    if (!i) return;
    int l = ls[i], r = rs[i];
    dfs(l, h[i]);
    dfs(r, h[i]);
    sz[i] = sz[l] + sz[r] + 1;
    // 上面的两块，中间断开了，互不影响：一共放 j 个，左边放几个，右边放剩下的
    vector<long long> g(k + 1);
    for (int j = 0; j <= min(k, sz[i]); j++)
        for (int p = 0; p <= j; p++) g[j] = (g[j] + (long long)f[l][p] * f[r][j - p]) % MOD;
    // 下面是一个长方形，宽 sz[i]，高 h[i] - low。上面放 p 个，占掉了 p 列，这里放剩下的
    for (int j = 0; j <= min(k, sz[i]); j++) {
        long long sum = 0;
        for (int p = 0; p <= j; p++) {
            int q = j - p;
            sum += g[p] * C(sz[i] - p, q) % MOD * C(h[i] - low, q) % MOD * fac[q] % MOD;
        }
        f[i][j] = sum % MOD;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> h[i];
    fac[0] = 1;
    for (int i = 1; i < H; i++) fac[i] = (long long)fac[i - 1] * i % MOD;
    inv[H - 1] = power(fac[H - 1], MOD - 2);
    for (int i = H - 1; i; i--) inv[i - 1] = (long long)inv[i] * i % MOD;
    for (int i = 1; i <= n; i++) {
        int last = 0;
        while (top && h[st[top]] > h[i]) last = st[top--];
        ls[i] = last;
        if (top) rs[st[top]] = i;
        st[++top] = i;
    }
    f[0][0] = 1;  // 空的，放 0 个，一种
    dfs(st[1], 0);
    cout << f[st[1]][k] << "\n";
    return 0;
}
