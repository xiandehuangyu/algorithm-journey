// m×n 的格子，每格涂三种颜色里的一种，上下左右挨着的不能一样，有几种涂法
// 对应原库：class126/Code02_GridPainting.java
// 测试链接：https://leetcode.cn/problems/painting-a-grid-with-three-different-colors/
//
// 输入：一行两个数，m n。m 最大 5，n 最大 1000
// 输出：有几种涂法，对 1000000007 取余
// 样例输入：
// 2 2
// 样例输出：
// 18

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int colorTheGrid(int m, int n) {
    const int MOD = 1000000007;
    int pw[6] = {1};  // pw[j]：3 的 j 次方，就是三进制里第 j 位的 1
    for (int j = 1; j <= m; j++) pw[j] = pw[j - 1] * 3;
    // 短的一边当列。轮廓线 s 是三进制的，第 c 位就是第 c 列最近涂的颜色
    vector<int> f(pw[m]), g(pw[m]);
    f[0] = 1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            fill(g.begin(), g.end(), 0);
            for (int s = 0; s < pw[m]; s++) {
                if (!f[s]) continue;
                int up = s / pw[j] % 3, left = j > 0 ? s / pw[j - 1] % 3 : -1;
                for (int x = 0; x < 3; x++) {
                    if ((i > 0 && x == up) || x == left) continue;  // 第 0 行的上面没有格子，不用比
                    int t = s + (x - up) * pw[j];                   // 第 j 位，从 up 换成 x
                    g[t] = (g[t] + f[s]) % MOD;
                }
            }
            swap(f, g);
        }
    int ans = 0;
    for (int x : f) ans = (ans + x) % MOD;
    return ans;
}
// ===== 提交区结束 =====

int main() {
    int m, n;
    cin >> m >> n;
    cout << colorTheGrid(m, n) << "\n";
    return 0;
}
