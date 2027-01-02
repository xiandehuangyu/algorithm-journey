// n 块砖排成一排，每块有重量。每次拿掉一块，花的力气是：和它连在一起的那一段，一共多重
// 一共有 n! 种拿的顺序，把每种顺序花的力气，全部加起来
// 对应原库：class151/Code06_RemovingBlocks.java
// 测试链接：https://www.luogu.com.cn/problem/AT_agc028_b
//
// 输入：第一行 n（最大 10^5）。第二行 n 个数，每块多重（最大 10^9）
// 输出：全部加起来，对 10^9 + 7 取余
// 样例输入：
// 2
// 1 2
// 样例输出：
// 9

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
const long long MOD = 1000000007;

long long inv[N];  // inv[i]：1/i
long long s[N];    // s[i]：1/1 + 1/2 + … + 1/i

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    inv[1] = s[1] = 1;
    long long fac = 1;  // n!
    for (int i = 2; i <= n; i++) {
        inv[i] = (MOD - MOD / i) * inv[MOD % i] % MOD;  // 第 63 章题目 2
        s[i] = (s[i - 1] + inv[i]) % MOD;
        fac = fac * i % MOD;
    }
    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        long long a;
        cin >> a;
        // 第 i 块平均被算几次：左边有 i 块，右边有 n - i + 1 块（都包括自己），自己多算了一次
        ans = (ans + a * (s[i] + s[n - i + 1] - 1)) % MOD;
    }
    cout << ans * fac % MOD << "\n";  // 一共 n! 种，平均数乘上去，就是总数
    return 0;
}
