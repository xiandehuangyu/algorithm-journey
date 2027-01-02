// 泰波那契数列：T(0) = 0，T(1) = T(2) = 1，后面每一项等于前三项相加。求 T(n)
// 对应原库：class098/Code04_TribonacciNumber.java
// 测试链接：https://leetcode.cn/problems/n-th-tribonacci-number/
//
// 输入：n（0 <= n <= 37）
// 输出：T(n)
// 样例输入：
// 5
// 样例输出：
// 7

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
typedef long long ll;
typedef vector<vector<ll>> Mat;

// 答案不超过 int，但是这里还是要用 long long：
// power 算到最后，会多做一次平方，那个结果用不上，但是会超过 int
Mat mul(const Mat& a, const Mat& b) {
    int n = a.size(), k = b.size(), m = b[0].size();
    Mat c(n, vector<ll>(m));
    for (int i = 0; i < n; i++)
        for (int x = 0; x < k; x++)
            for (int j = 0; j < m; j++) c[i][j] += a[i][x] * b[x][j];
    return c;
}

Mat power(Mat a, ll p) {
    int n = a.size();
    Mat ans(n, vector<ll>(n));
    for (int i = 0; i < n; i++) ans[i][i] = 1;
    for (; p > 0; p >>= 1) {
        if (p & 1) ans = mul(ans, a);
        a = mul(a, a);
    }
    return ans;
}

int tribonacci(int n) {
    if (n == 0) return 0;  // 下面要走 n - 2 步，n 太小的要单独处理
    if (n == 1) return 1;
    // 要看前三项，手里就拿三项：T(2)、T(1)、T(0)
    Mat start = {{1, 1, 0}};
    // 走一步，(a, b, c) 变成 (a + b + c, a, b)。一列一列地填
    Mat base = {{1, 1, 0},
                {1, 0, 1},
                {1, 0, 0}};
    return mul(start, power(base, n - 2))[0][0];
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    cout << tribonacci(n) << "\n";
    return 0;
}
