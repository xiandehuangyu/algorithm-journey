// n 行 m 列，每格涂 k 种颜色里的一种，上下左右挨着的不能一样。第一行和最后一行已经涂好了，有几种涂法
// 对应原库：class125/Code03_AdjacentDifferent1.java、class125/Code03_AdjacentDifferent2.java
// 测试链接：https://www.luogu.com.cn/problem/P2435
//
// 输入：第一行 n m k；第二行 m 个数，第一行的颜色；第三行 m 个数，最后一行的颜色。颜色是 0 到 k - 1
//       给的这两行，每一行里挨着的都不一样
//       k 是 1 或 2 的时候，n 最大 1000 万，m 最大 10 万；k 是 3 或 4 的时候，n 最大 100，m 最大 8
// 输出：有几种涂法，对 376544743 取余
// 样例输入：
// 3 2 3
// 1 0
// 1 0
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int MOD = 376544743, N = 100005;
int n, m, k, a[N], b[N];
int f[1 << 16], g[1 << 16];  // 轮廓线 s：每格用两位，第 c 格最近涂的颜色，在第 2c 和 2c + 1 位

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k;
    for (int j = 0; j < m; j++) cin >> a[j];
    for (int j = 0; j < m; j++) cin >> b[j];
    if (k <= 2 || n == 1) {
        // 只有两种颜色，每一行都和上一行正好相反，所以中间的都定了，隔一行就一样
        // 只有一种颜色，或者只有一行，也在这里一起算
        bool ok = k > 1 || n == 1;
        for (int j = 0; j < m; j++)
            if ((a[j] == b[j]) != (n % 2 == 1)) ok = false;
        cout << ok << "\n";
        return 0;
    }
    int start = 0;
    for (int j = 0; j < m; j++) start |= a[j] << 2 * j;
    f[start] = 1;  // 第一行已经涂好了，从第二行开始
    for (int i = 1; i < n - 1; i++)
        for (int j = 0; j < m; j++) {
            fill(g, g + (1 << 2 * m), 0);
            for (int s = 0; s < 1 << 2 * m; s++) {
                if (!f[s]) continue;
                int up = s >> 2 * j & 3, left = j > 0 ? s >> 2 * (j - 1) & 3 : -1;
                for (int x = 0; x < k; x++) {
                    if (x == up || x == left) continue;
                    int t = (s & ~(3 << 2 * j)) | x << 2 * j;  // 先把这两位清成 0，再写上 x
                    g[t] = (g[t] + f[s]) % MOD;
                }
            }
            swap(f, g);
        }
    int ans = 0;
    for (int s = 0; s < 1 << 2 * m; s++) {
        bool ok = true;  // 现在 s 就是倒数第二行，和最后一行，每一列都不能一样
        for (int j = 0; j < m; j++)
            if ((s >> 2 * j & 3) == b[j]) ok = false;
        if (ok) ans = (ans + f[s]) % MOD;
    }
    cout << ans << "\n";
    return 0;
}
