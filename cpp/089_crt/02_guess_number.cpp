// 一个数 x，减去 r[i] 以后，是 m[i] 的倍数，一共 n 个条件，除数两两没有公约数（除了 1）。求最小的 x，可以是 0
// 对应原库：class141/Code03_GuessNumber.java
// 测试链接：https://www.luogu.com.cn/problem/P3868
//
// 输入：第一行 n（最大 10）；第二行 n 个 r（绝对值不超过 10^9，可能是负数）；
//       第三行 n 个 m（最大 6000），所有的 m 乘起来不超过 10^18
// 输出：最小的 x
// 样例输入：
// 3
// 1 2 3
// 2 3 5
// 样例输出：
// 23

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 15;
int n;
ll m[N], r[N];

int main() {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> r[i];
    for (int i = 1; i <= n; i++) cin >> m[i];
    ll x = 0, step = 1;
    for (int i = 1; i <= n; i++) {
        r[i] = (r[i] % m[i] + m[i]) % m[i];  // 可能是负数，也可能比 m[i] 大，先变成 0 到 m[i] - 1
        // 每次加前面所有除数的乘积，前面的余数都不变。跳到这个条件也对为止，最多跳 m[i] 次
        while (x % m[i] != r[i]) x += step;
        step *= m[i];
    }
    cout << x << "\n";
    return 0;
}
