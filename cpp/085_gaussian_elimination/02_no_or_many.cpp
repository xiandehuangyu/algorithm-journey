// n 个方程，n 个未知数。没有解打印 -1，有无数组解打印 0，正好一组解就打印出来
// 对应原库：class133/Code02_GaussAdd.java、class133/ShowDetails.java
// 测试链接：https://www.luogu.com.cn/problem/P2455
//
// 输入：第一行 n；接着 n 行，每行 n + 1 个整数：每个未知数前面的数，和等号右边的数
// 输出：-1，或者 0，或者 n 行，每行写成 x1=1.00 这样，保留两位小数
// 样例输入：
// 3
// 2 -1 1 1
// 4 1 -1 5
// 1 1 1 0
// 样例输出：
// x1=1.00
// x2=0.00
// x3=-1.00

#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-7;
int n;
double a[55][55];

// 返回一共用掉了几行，也就是有几个未知数，能靠某一行定下来
int gauss() {
    int r = 0;  // 前 r 行已经用掉了
    for (int c = 1; c <= n; c++) {
        int p = r + 1;
        for (int i = r + 2; i <= n; i++)
            if (fabs(a[i][c]) > fabs(a[p][c])) p = i;
        // 这个未知数没有行可以用。一行都没用掉，所以 r 不变，那一行留给下一个未知数
        if (fabs(a[p][c]) < EPS) continue;
        r++;
        swap(a[p], a[r]);
        for (int j = n + 1; j >= c; j--) a[r][j] /= a[r][c];
        for (int i = 1; i <= n; i++) {
            if (i == r) continue;
            double t = a[i][c];
            for (int j = c; j <= n + 1; j++) a[i][j] -= t * a[r][j];
        }
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n + 1; j++) cin >> a[i][j];
    int r = gauss();
    // 没用掉的行，左边全是 0。右边不是 0，就是 0 = 5 这样的，不可能。要先看这个，再看是不是很多解
    for (int i = r + 1; i <= n; i++)
        if (fabs(a[i][n + 1]) >= EPS) {
            cout << -1 << "\n";
            return 0;
        }
    if (r < n) {
        cout << 0 << "\n";
        return 0;
    }
    // n 行全用掉了，第 i 行就是第 i 个未知数
    cout << fixed << setprecision(2);
    for (int i = 1; i <= n; i++) {
        double x = a[i][n + 1];
        cout << "x" << i << "=" << (fabs(x) < 0.005 ? 0.0 : x) << "\n";
    }
    return 0;
}
