// n 次考试，第 i 次有 b 道题，答对了 a 道。丢掉 k 次，剩下的：答对的总数 ÷ 题目的总数，最大是多少？
// 对应原库：class138/Code01_DroppingTests.java、class138/Other1.java
// 测试链接：https://www.luogu.com.cn/problem/P10505
//
// 输入：有很多组，每组三行：n（最大 1000）k；n 个 a；n 个 b（最大 10 的 9 次方，a 不超过 b）。最后一行是 0 0
// 输出：每组一个整数，比值乘 100，四舍五入
// 样例输入：
// 3 1
// 5 0 2
// 5 1 6
// 4 2
// 1 2 7 9
// 5 6 7 9
// 0 0
// 样例输出：
// 83
// 100

#include <bits/stdc++.h>
using namespace std;

int n, k;
double a[1005], b[1005], c[1005];

// 比值能不能到 x？也就是 a 的和，能不能不少于 b 的和 × x
// 移到一边，每次考试的得分就是 a - x × b。挑得分最大的 k 个，加起来不是负数就能
bool check(double x) {
    for (int i = 1; i <= n; i++) c[i] = a[i] - x * b[i];
    sort(c + 1, c + n + 1, greater<double>());
    double sum = 0;
    for (int i = 1; i <= k; i++) sum += c[i];
    return sum >= 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n >> k && n) {
        k = n - k;  // 丢掉 k 次，就是留下 n - k 次
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= n; i++) cin >> b[i];
        double l = 0, r = 1;             // a 不超过 b，所以比值不超过 1
        for (int t = 1; t <= 50; t++) {  // 每次少一半，50 次以后，误差比 10 的 -14 次方还小
            double m = (l + r) / 2;
            if (check(m)) l = m;
            else r = m;
        }
        // 正好是 82.5 的时候，算出来可能是 82.4999999，就会少 1。所以先加上一个很小的数
        cout << (int)(l * 100 + 0.5 + 1e-9) << "\n";
    }
    return 0;
}
