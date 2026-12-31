// n 个数。m 次操作：从第 y 个开始，每隔 x 个，就加上 z，一直加到最后；或者问一段加起来是多少，除以 10^9 + 7 的余数
// 对应原库：class175/Code04_Initialization1.java、class175/Code04_Initialization2.java
// 测试链接：https://www.luogu.com.cn/problem/P5309
//
// 输入：第一行 n、m（最大都是 2 * 10^5）；第二行 n 个数（0 到 10^9 + 7）；后面 m 行，有两种：
//       1 x y z：第 y、y + x、y + 2x……个数，都加上 z（0 到 10^9 + 7）。y 不会比 x 大
//       2 l r：问第 l 个到第 r 个，加起来是多少
// 输出：每问一行，加起来除以 10^9 + 7 的余数
// 样例输入：
// 5 6
// 1 2 3 4 5
// 2 2 4
// 1 1 1 1
// 2 2 4
// 2 1 3
// 1 2 1 2
// 2 1 3
// 样例输出：
// 9
// 12
// 9
// 13

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, B = 450, K = 160, MOD = 1e9 + 7;  // B 是一块放几个，K 是多小算小

int n, m;
long long a[N], sum[N / B + 1];  // x 大的，直接加在数上，也加在这一块的小计上
long long pre[K][K];             // x 小的，只记一笔。pre[x][j]：每 x 个里面，前 j 个一共多加了几

void add(int x, int y, int z) {
    if (x < K) {
        for (int j = y + 1; j <= x; j++) pre[x][j] += z;
    } else {
        for (int i = y; i < n; i += x) a[i] += z, sum[i / B] += z;
    }
}

// 位置 l 到 r - 1，加起来
int ask(int l, int r) {
    long long ans = 0;
    for (int i = l; i < r;)
        if (i % B == 0 && i + B <= r) {
            ans += sum[i / B];
            i += B;
        } else {
            ans += a[i];
            i++;
        }
    // 每个小的 x 都看一遍。前 r 个里，完整的有 r / x 遍，还多出来 r % x 个。前 l 个也是，减一减
    for (int x = 1; x < K; x++)
        ans += pre[x][x] % MOD * (r / x - l / x) + pre[x][r % x] - pre[x][l % x];
    return (ans % MOD + MOD) % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i], sum[i / B] += a[i];
    while (m--) {
        int op, x, y, z;
        cin >> op >> x >> y;
        if (op == 1) {
            cin >> z;
            add(x, y - 1, z);
        } else {
            cout << ask(x - 1, y) << "\n";
        }
    }
    return 0;
}
