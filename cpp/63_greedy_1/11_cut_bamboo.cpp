// 一根长度是 n 的竹子，砍成若干段（至少砍一刀），每段都是正整数。每段的长度乘起来，最大是多少，取余 1e9 + 7
// 对应原库：class090/Code01_CuttingBamboo.java
// 测试链接：https://leetcode.cn/problems/jian-sheng-zi-ii-lcof/
//
// 输入：n
// 输出：最大的乘积，取余 1e9 + 7
// 样例输入：
// 12
// 样例输出：
// 81

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
const int MOD = 1e9 + 7;

long long power(long long x, int n) {  // x 的 n 次方，快速幂（第 20 章）
    long long ans = 1;
    for (; n > 0; n >>= 1) {
        if (n & 1) ans = ans * x % MOD;
        x = x * x % MOD;
    }
    return ans;
}

int cuttingBamboo(int bamboo_len) {
    int n = bamboo_len;
    if (n <= 3) return n - 1;  // 一定要砍一刀：2 砍成 1 和 1，3 砍成 1 和 2
    if (n % 3 == 0) return power(3, n / 3);
    if (n % 3 == 2) return power(3, n / 3) * 2 % MOD;
    return power(3, n / 3 - 1) * 4 % MOD;  // 剩下 1 太浪费，少砍一个 3，和它凑成 4
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cout << cuttingBamboo(n) << "\n";
    return 0;
}
