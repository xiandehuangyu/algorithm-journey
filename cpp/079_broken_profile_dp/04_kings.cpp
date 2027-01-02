// n×n 的棋盘上放 k 个国王，互相打不到，有几种放法。国王能打到周围的 8 格
// 对应原库：class125/Code04_KingsFighting1.java、class125/Code04_KingsFighting2.java
// 测试链接：https://www.luogu.com.cn/problem/P1896
//
// 输入：一行两个数，n k
// 输出：有几种放法
// 样例输入：
// 3 2
// 样例输出：
// 16

#include <bits/stdc++.h>
using namespace std;

int n, k;
// f[s][lu][c]：轮廓线是 s，左上角有没有国王是 lu，一共放了 c 个，有几种
long long f[1 << 9][2][82], g[1 << 9][2][82];

int main() {
    cin >> n >> k;
    f[0][0][0] = 1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            memset(g, 0, sizeof g);
            for (int s = 0; s < 1 << n; s++) {
                int left = j > 0 ? s >> (j - 1) & 1 : 0, up = s >> j & 1;
                int ru = s >> (j + 1) & 1;    // 右上角。最后一列没有右上角，这一位也一定是 0
                int nx = j + 1 < n ? up : 0;  // 这一格的上面，就是下一格的左上角。换行了就没有
                for (int lu = 0; lu < 2; lu++) {
                    bool can = !left && !lu && !up && !ru;  // 填过的格子里，挨着的只有这四个
                    for (int c = 0; c <= k; c++) {
                        long long x = f[s][lu][c];
                        if (!x) continue;
                        g[s & ~(1 << j)][nx][c] += x;                     // 不放
                        if (can && c < k) g[s | 1 << j][nx][c + 1] += x;  // 放
                    }
                }
            }
            swap(f, g);
        }
    long long ans = 0;
    for (int s = 0; s < 1 << n; s++) ans += f[s][0][k];
    cout << ans << "\n";
    return 0;
}
