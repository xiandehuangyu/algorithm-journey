// 砖块一共 n 层，第 1 层 n 块，往下每层少一块。敲第 i 层第 j 块以前，要先敲掉上一层的第 j 块和第 j + 1 块。最多敲 m 块，最多得多少分
// 对应原库：class132/Code05_DiggingBricks1.java、class132/Code05_DiggingBricks2.java
// 测试链接：https://www.luogu.com.cn/problem/P1437
//
// 输入：第一行 n m；接着 n 行，每行是一层砖块的分，第 i 行有 n - i + 1 个数
// 输出：最多得多少分
// 样例输入：
// 4 5
// 2 2 3 4
// 8 2 7
// 2 3
// 49
// 样例输出：
// 19

#include <bits/stdc++.h>
using namespace std;

int n, m, s[55][55];  // s[x][j]：第 j 列，最上面 x 块，一共多少分
int f[55][55][1300];  // f[j][x][k]：从第 j 列到最右边，第 j 列至少敲 x 块，一共最多敲 k 块，最多多少分

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n - i + 1; j++) {
            cin >> s[i][j];
            s[i][j] += s[i - 1][j];
        }
    for (int j = n; j >= 1; j--)                // 从右往左，一列一列地敲
        for (int x = n - j + 1; x >= 0; x--) {  // 从多到少，f[j][x + 1] 才算好了
            // 敲 x 块，右边一列至少要 x - 1 块，再右边一列至少要 x - 2 块……所以 k 至少是 1 + 2 + … + x
            // 至少 x 块，就是至少 x + 1 块，或者正好 x 块，选大的
            for (int k = x * (x + 1) / 2; k <= m; k++)
                f[j][x][k] = max(f[j][x + 1][k], f[j + 1][max(0, x - 1)][k - x] + s[x][j]);
        }
    cout << f[1][0][m] << "\n";
    return 0;
}
