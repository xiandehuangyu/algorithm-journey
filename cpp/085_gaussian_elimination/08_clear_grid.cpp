// n 行 m 列的格子，每个是 0、1、2。刷一下某一格，它自己加 2，上下左右的都加 1，加到 3 就变回 0
// 怎么刷，能全变成 0？保证能做到，随便打印一种
// 对应原库：class135/Code01_GamblerBo.java
// 测试链接：https://acm.hdu.edu.cn/showproblem.php?pid=5755
//
// 输入：第一行有几组；每组第一行 n m，接着 n 行，每行 m 个数。n、m 最大 30
// 输出：每组先打印一共刷几下，再打印每一下刷哪一格，第几行第几列
// 样例输入：
// 1
// 2 2
// 1 2
// 2 0
// 样例输出：
// 1
// 1 1

#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;

const int P = 3;
int a[905][905];  // a[i][j]：刷一下第 j 格，第 i 格加几。最后一列：第 i 格还差几，才变成 0
int x[905];       // 第 j 格刷几下
int col[905];     // col[i]：第 i 行，用来算第几格

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    const int dx[4] = {0, 0, 1, -1}, dy[4] = {1, -1, 0, 0};
    int T, n, m;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        int s = n * m;  // 一共有 s 格，就是 s 个未知数，s 个方程
        memset(a, 0, sizeof a);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                int id = i * m + j + 1, v;
                cin >> v;
                a[id][s + 1] = (P - v) % P;
                a[id][id] = 2;
                for (int d = 0; d < 4; d++) {
                    int u = i + dx[d], w = j + dy[d];
                    if (u >= 0 && u < n && w >= 0 && w < m) a[id][u * m + w + 1] = 1;
                }
            }
        // 只消下面的行，不消上面的。大部分格子都是 0，这样快很多
        int r = 0;
        for (int c = 1; c <= s; c++) {
            int p = r + 1;
            while (p <= s && !a[p][c]) p++;
            if (p > s) continue;
            col[++r] = c;
            for (int j = c; j <= s + 1; j++) swap(a[p][j], a[r][j]);
            int v = a[r][c];  // 除以 3 的时候，1 的逆元是 1，2 的逆元是 2，都是自己
            for (int j = c; j <= s + 1; j++) a[r][j] = a[r][j] * v % P;
            for (int i = r + 1; i <= s; i++) {
                int t = a[i][c];
                if (!t) continue;
                for (int j = c; j <= s + 1; j++) a[i][j] = (a[i][j] + (P - t) * a[r][j]) % P;
            }
        }
        // 随便一种就行，所以没有行管的格子，都不刷。别的从下往上算，它后面的都已经算好了
        memset(x, 0, sizeof x);
        int sum = 0;
        for (int i = r; i >= 1; i--) {
            int c = col[i], v = a[i][s + 1];
            for (int j = c + 1; j <= s; j++) v += (P - a[i][j]) * x[j];
            x[c] = v % P;
            sum += x[c];
        }
        cout << sum << "\n";
        for (int j = 1; j <= s; j++)
            for (int k = 0; k < x[j]; k++) cout << (j - 1) / m + 1 << " " << (j - 1) % m + 1 << "\n";
    }
    return 0;
}
