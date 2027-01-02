// n 维空间里有一个球，知道球面上 n + 1 个点，求球心
// 对应原库：class133/Code03_SphereCenter.java
// 测试链接：https://www.luogu.com.cn/problem/P4035
//
// 输入：第一行 n；接着 n + 1 行，每行 n 个小数，是一个点的坐标。n 最大 10
// 输出：一行 n 个小数，球心的坐标，保留三位小数
// 样例输入：
// 2
// 0.0 0.0
// -1.0 1.0
// 1.0 0.0
// 样例输出：
// 0.500 1.500

#include <bits/stdc++.h>
using namespace std;

int n;
double d[15][15];  // d[i][j]：第 i 个点的第 j 个坐标
double a[15][15];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n + 1; i++)
        for (int j = 1; j <= n; j++) cin >> d[i][j];
    // 球心到第 i 个点、到第 i + 1 个点，一样远。两个式子相减，平方就没有了，剩下的只有加减
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            a[i][j] = 2 * (d[i][j] - d[i + 1][j]);
            a[i][n + 1] += d[i][j] * d[i][j] - d[i + 1][j] * d[i + 1][j];
        }
    // 题目保证有解，所以每一列都找得到，不用判断是不是 0
    for (int c = 1; c <= n; c++) {
        int p = c;
        for (int i = c + 1; i <= n; i++)
            if (fabs(a[i][c]) > fabs(a[p][c])) p = i;
        swap(a[p], a[c]);
        for (int j = n + 1; j >= c; j--) a[c][j] /= a[c][c];
        for (int i = 1; i <= n; i++) {
            if (i == c) continue;
            double t = a[i][c];
            for (int j = c; j <= n + 1; j++) a[i][j] -= t * a[c][j];
        }
    }
    cout << fixed << setprecision(3);
    for (int i = 1; i <= n; i++) {
        double x = a[i][n + 1];
        cout << (fabs(x) < 0.0005 ? 0.0 : x) << (i < n ? " " : "\n");
    }
    return 0;
}
