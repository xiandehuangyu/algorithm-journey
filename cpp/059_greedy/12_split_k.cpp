// 把 n 分成正好 k 份，每份都是正整数，乘起来最大是多少，取余 1e9 + 7。n 和 k 最大 10^12
// 对应原库：class090/Code02_MaximumProduct.java
// 测试链接：无
//
// 输入：n k（k 不超过 n）
// 输出：最大的乘积，取余 1e9 + 7
// 样例输入：
// 17 5
// 样例输出：
// 432

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

long long power(long long x, long long n) {  // x 的 n 次方
    long long ans = 1;
    x %= MOD;  // x 可能有 10^12，不先取余，x * x 会超出 long long
    for (; n > 0; n >>= 1) {
        if (n & 1) ans = ans * x % MOD;
        x = x * x % MOD;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n, k;  // 原库的参数是 int，这里按题目说的范围，用 long long
    cin >> n >> k;
    // 每一份要尽量一样大：先每份 a 个，多出来的 b 个，分给其中 b 份，每份多 1
    long long a = n / k, b = n % k;
    cout << power(a + 1, b) * power(a, k - b) % MOD << "\n";
    return 0;
}
