// 种草：有几种种法。写法 2：一格一格地填，只记住轮廓线
// 对应原库：class125/Code01_CornFields2.java、class125/Code01_CornFields3.java
// 测试链接：https://www.luogu.com.cn/problem/P1879
//
// 输入：第一行 n m；接着 n 行，每行 m 个数，1 能种草，0 不能。种了草的两格，不能上下左右挨着
// 输出：一共有几种种法，对 1 亿取余。一格都不种，也算一种
// 样例输入：
// 2 3
// 1 1 1
// 0 1 0
// 样例输出：
// 9

#include <bits/stdc++.h>
using namespace std;

const int MOD = 100000000;
int n, m;
// 轮廓线 s：第 c 位，就是第 c 列最近填的那一格，种了没有
// f[s]：填这一格之前，轮廓线是 s 的有几种；g[s]：填完以后
int f[1 << 12], g[1 << 12];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    f[0] = 1;  // 第 0 行的上面，当作什么都没种
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            int can;
            cin >> can;
            fill(g, g + (1 << m), 0);
            for (int s = 0; s < 1 << m; s++) {
                if (!f[s]) continue;
                int up = s >> j & 1, left = j > 0 ? s >> (j - 1) & 1 : 0;
                // 填完这一格，它上面的那一格就用不到了，所以第 j 位换成这一格
                int a = s & ~(1 << j), b = s | 1 << j;
                g[a] = (g[a] + f[s]) % MOD;                           // 不种
                if (can && !up && !left) g[b] = (g[b] + f[s]) % MOD;  // 种
            }
            swap(f, g);
        }
    int ans = 0;
    for (int s = 0; s < 1 << m; s++) ans = (ans + f[s]) % MOD;
    cout << ans << "\n";
    return 0;
}
