// n 个数，不会变。每次问：第 l 个到第 r 个，所有数的最大公约数是几？
// 对应原库：class117/Code03_SparseTableGCD.java
// 测试链接：https://www.luogu.com.cn/problem/P1890
//
// 输入：第一行 n（最大 1000）、m（最大 10^6）；第二行 n 个数（最大 10^9）；下面 m 行，每行 l r
// 输出：每次问，输出一行
// 样例输入：
// 5 3
// 4 12 3 6 7
// 1 3
// 2 3
// 5 5
// 样例输出：
// 1
// 3
// 7

#include <bits/stdc++.h>
using namespace std;

const int N = 1005, H = 10;  // 2 的 10 次方是 1024，超过了 1000，所以一共 10 层
int n, m;
int g[H][N];  // g[p][i]：从第 i 个开始，一共 2 的 p 次方个数的最大公约数

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> g[0][i];
    for (int p = 1; p < H; p++)
        for (int i = 1; i + (1 << p) - 1 <= n; i++)
            g[p][i] = gcd(g[p - 1][i], g[p - 1][i + (1 << (p - 1))]);
    while (m--) {
        int l, r;
        cin >> l >> r;
        int p = __lg(r - l + 1);
        // 中间重叠的数算了两次，也不要紧：一个数和自己的最大公约数，还是它自己
        cout << gcd(g[p][l], g[p][r - (1 << p) + 1]) << "\n";
    }
    return 0;
}
