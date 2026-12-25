// n 个村子，知道每个村子的位置 x、y，和高度 z。修 n - 1 条路，把它们都连起来
// 一条路的长度，是两个位置的直线距离。花费，是高度差。让：花费的和 ÷ 长度的和，最小
// 对应原库：class138/Code03_DesertKing.java、class138/Other3.java
// 测试链接：http://poj.org/problem?id=2728
//
// 输入：有很多组，每组第一行 n（最大 1000），接着 n 行，每行 x y（小于 10000）z（小于 1000 万）。最后一行是 0
// 输出：每组一个数，保留三位小数
// 样例输入：
// 4
// 0 0 0
// 0 1 1
// 1 1 2
// 1 0 3
// 0
// 样例输出：
// 1.000

// POJ 的编译器很老，头文件要一个一个写
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;

const int N = 1005;
int n;
double x[N], y[N], z[N];
double cost[N][N], len[N][N];
double d[N];  // 还没有连上的点，离已经连好的那一块，最短是多少
bool in[N];   // 连上了没有

// 比值能不能不超过 v？也就是花费的和 - v × 长度的和，能不能不是正数
// 把每条路的长短，都换成 花费 - v × 长度，要加起来最小，就是最小生成树
bool check(double v) {
    for (int i = 1; i <= n; i++) {
        d[i] = 1e18;
        in[i] = false;
    }
    d[1] = 0;
    double sum = 0;
    for (int t = 1; t <= n; t++) {
        int u = 0;
        for (int i = 1; i <= n; i++)
            if (!in[i] && (u == 0 || d[i] < d[u])) u = i;
        in[u] = true;
        sum += d[u];
        for (int i = 1; i <= n; i++)
            if (!in[i]) d[i] = min(d[i], cost[u][i] - v * len[u][i]);
    }
    return sum <= 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    while (cin >> n && n) {
        for (int i = 1; i <= n; i++) cin >> x[i] >> y[i] >> z[i];
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) {
                cost[i][j] = fabs(z[i] - z[j]);
                len[i][j] = sqrt((x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j]));
            }
        double l = 0, r = 1e7;           // 高度差最大 1000 万，两个村子最近是 1
        for (int t = 1; t <= 45; t++) {  // 45 次以后，误差比 10 的 -6 次方还小
            double m = (l + r) / 2;
            if (check(m)) r = m;
            else l = m;
        }
        cout << fixed << setprecision(3) << r << "\n";
    }
    return 0;
}
