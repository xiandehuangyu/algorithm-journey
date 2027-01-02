// 选出一些数，挨着的两个至少选一个。平均数最大是多少，中位数最大是多少
// 对应原库：class128/Code05_MaximizeMedian1.java、class128/Code05_MaximizeMedian2.java
// 测试链接：https://atcoder.jp/contests/abc236/tasks/abc236_e
//
// 输入：第一行 n；第二行 n 个数
// 输出：两行，最大的平均数（误差不超过 0.001），最大的中位数。有偶数个，中位数是中间靠前的那个
// 样例输入：
// 6
// 2 1 2 1 1 10
// 样例输出：
// 4.000000
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, a[N];
double w[N];  // 每个数算几分

// 挨着的两个至少选一个，加起来最多几分
double best() {
    double take = 0, skip = 0;  // 上一个选了，上一个没选
    for (int i = 0; i < n; i++) {
        double t = max(take, skip) + w[i];
        skip = take;  // 这一个不选，上一个就一定要选
        take = t;
    }
    return max(take, skip);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    double lo = 0, hi = 1e9;
    for (int k = 0; k < 60; k++) {  // 平均数能不能到 mid：每个数都减去 mid，加起来能不能 >= 0
        double mid = (lo + hi) / 2;
        for (int i = 0; i < n; i++) w[i] = a[i] - mid;
        (best() >= 0 ? lo : hi) = mid;
    }
    cout << fixed << setprecision(6) << lo << "\n";
    int l = 1, r = 1e9;
    while (l < r) {  // 中位数能不能到 mid：够大的算 1 分，不够的算 -1 分，加起来能不能 > 0
        int mid = l + (r - l + 1) / 2;
        for (int i = 0; i < n; i++) w[i] = a[i] >= mid ? 1 : -1;
        if (best() > 0) l = mid;
        else r = mid - 1;
    }
    cout << l << "\n";
    return 0;
}
