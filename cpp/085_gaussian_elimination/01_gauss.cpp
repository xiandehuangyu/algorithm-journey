// n 个方程，n 个未知数，全是加减法。正好有一组解，就打印出来，否则打印 No Solution
// 对应原库：class133/Code01_GaussAdd.java
// 测试链接：https://www.luogu.com.cn/problem/P3389
//
// 输入：第一行 n；接着 n 行，每行 n + 1 个整数：每个未知数前面的数，和等号右边的数
// 输出：n 行，每行一个数，保留两位小数
// 样例输入：
// 3
// 1 3 4 5
// 1 4 7 3
// 9 3 2 2
// 样例输出：
// -0.97
// 5.18
// -2.39

#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-7;  // 小数算出来有误差，绝对值比它还小的，就当成 0
int n;
double a[105][105];  // a[i][j]：第 i 个方程里，第 j 个未知数前面的数。第 n + 1 列是等号右边的数

// 消完以后，第 c 行只剩下第 c 个未知数，答案就是 a[c][n + 1]。没有唯一的解，返回 false
bool gauss() {
    for (int c = 1; c <= n; c++) {
        // 前 c - 1 行已经用掉了。在剩下的行里，挑绝对值最大的：除以很小的数，误差会变得很大
        int p = c;
        for (int i = c + 1; i <= n; i++)
            if (fabs(a[i][c]) > fabs(a[p][c])) p = i;
        if (fabs(a[p][c]) < EPS) return false;  // 剩下的行里都没有它，它就定不下来
        swap(a[p], a[c]);
        // 从右往左除。a[c][c] 自己最后才变，不然后面的就除错了
        for (int j = n + 1; j >= c; j--) a[c][j] /= a[c][c];
        for (int i = 1; i <= n; i++) {
            if (i == c) continue;
            double t = a[i][c];  // 先存下来，减着减着它就变成 0 了
            for (int j = c; j <= n + 1; j++) a[i][j] -= t * a[c][j];
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n + 1; j++) cin >> a[i][j];
    if (!gauss()) {
        cout << "No Solution\n";
        return 0;
    }
    cout << fixed << setprecision(2);
    for (int i = 1; i <= n; i++) {
        double x = a[i][n + 1];
        cout << (fabs(x) < 0.005 ? 0.0 : x) << "\n";  // 免得打印出 -0.00
    }
    return 0;
}
