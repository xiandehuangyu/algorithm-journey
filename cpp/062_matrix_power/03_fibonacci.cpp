// 斐波那契数列：F(1) = F(2) = 1，后面每一项等于前两项相加。求 F(n) 对 10^9+7 取余
// 对应原库：class098/Code02_FibonacciNumber.java、class098/Code03_ClimbingStairs.java（爬楼梯的答案就是 F(n + 1)）
// 测试链接：https://www.luogu.com.cn/problem/P1962（原库用的是力扣 509，n 最大 30，一项一项加也能过）
//
// 输入：n（1 <= n < 2^63）
// 输出：F(n) 对 10^9+7 取余
// 样例输入：
// 10
// 样例输出：
// 55

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<vector<ll>> Mat;
const ll MOD = 1e9 + 7;

Mat mul(const Mat& a, const Mat& b) {
    int n = a.size(), k = b.size(), m = b[0].size();
    Mat c(n, vector<ll>(m));
    for (int i = 0; i < n; i++)
        for (int x = 0; x < k; x++)
            for (int j = 0; j < m; j++) c[i][j] = (c[i][j] + a[i][x] * b[x][j]) % MOD;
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

int main() {
    ll n;  // 接近 2^63，一定要用 long long
    cin >> n;
    // 手里一直拿着相邻的两项（后一项，前一项）。开始是 F(1) = 1 和 F(0) = 0
    Mat start = {{1, 0}};
    // 走一步，(a, b) 变成 (a + b, a)。
    // 第 1 列是新的第 1 个：a 要 1 份，b 要 1 份。第 2 列是新的第 2 个：a 要 1 份，b 不要
    Mat base = {{1, 1},
                {1, 0}};
    // 从 F(1) 走到 F(n)，要走 n - 1 步
    cout << mul(start, power(base, n - 1))[0][0] << "\n";
    return 0;
}
