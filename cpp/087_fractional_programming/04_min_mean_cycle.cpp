// 有向图，每条边上有一个数。沿着边走一圈，回到出发的点，这一圈的平均数 = 边上的数加起来 ÷ 走了几条边
// 所有的圈里，最小的平均数是多少？
// 对应原库：class138/Code04_MinimumAverageCircle.java、class138/Other4.java
// 测试链接：https://www.luogu.com.cn/problem/P3199
//
// 输入：第一行 n（最大 3000）m（最大 10000）；接着 m 行，每行 u v w，从 u 到 v 的边，上面的数是 w，可能是小数，绝对值不超过 1000 万
// 输出：保留 8 位小数。一定有圈
// 样例输入：
// 4 5
// 1 2 5
// 2 3 5
// 3 1 5
// 2 4 3
// 4 1 3
// 样例输出：
// 3.66666667

#include <bits/stdc++.h>
using namespace std;

const int M = 10005;
int n, m, u[M], v[M];
double w[M], d[3005];

// 有没有一圈，平均数比 x 小？每条边都减去 x，就是问有没有一圈，加起来是负数
bool check(double x) {
    fill(d, d + n + 1, 0);  // 从哪个点开始都可以，所以都是 0
    for (int t = 1; t <= n; t++) {
        bool change = false;
        for (int i = 1; i <= m; i++)
            if (d[u[i]] + w[i] - x < d[v[i]]) {
                d[v[i]] = d[u[i]] + w[i] - x;
                change = true;
            }
        if (!change) return false;
    }
    return true;  // 做了 n 轮，还在变小，就是有负环
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) cin >> u[i] >> v[i] >> w[i];
    double l = -1e7, r = 1e7;
    for (int t = 1; t <= 55; t++) {  // 2000 万，少一半，做 55 次，误差比 10 的 -9 次方还小
        double x = (l + r) / 2;
        if (check(x)) r = x;
        else l = x;
    }
    cout << fixed << setprecision(8) << l << "\n";
    return 0;
}
