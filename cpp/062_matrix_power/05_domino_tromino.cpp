// 用 2 × 1 的长条和 L 形的三格砖（都可以旋转），铺满 2 × n 的地面，有几种铺法？对 10^9+7 取余
// 对应原库：class098/Code05_DominoTromino.java
// 测试链接：https://leetcode.cn/problems/domino-and-tromino-tiling/
//
// 输入：n（1 <= n <= 1000）
// 输出：铺法的个数
// 样例输入：
// 4
// 样例输出：
// 11

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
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

// 写法 1：把两种形状都放进矩阵，不用化简。
// 满(n)：2 × n 正好铺满的铺法。多(n)：2 × n 的右边，再多出来一格的铺法。
//   满(n + 1) = 满(n) + 满(n - 1) + 2 × 多(n - 1)
//   多(n)     = 满(n - 1) + 多(n - 1)
int numTilings(int n) {
    // 手里拿三个数：满(n)、满(n - 1)、多(n - 1)。n = 1 的时候是 1、1、0
    Mat start = {{1, 1, 0}};
    Mat base = {{1, 1, 0},
                {1, 0, 1},
                {2, 0, 1}};
    return mul(start, power(base, n - 1))[0][0];
}
// ===== 提交区结束 =====

// ===== 提交区2开始 =====（要连同上面的 mul、power 一起交，名字改成 numTilings）
// 写法 2：先用最慢的办法打出前几个答案 1 2 5 11 24 53 117，
// 看出规律 f(n) = 2 × f(n - 1) + f(n - 3)，再写矩阵
int numTilings2(int n) {
    if (n <= 2) return n;
    Mat start = {{5, 2, 1}};  // f(3)、f(2)、f(1)
    Mat base = {{2, 1, 0},
                {0, 0, 1},
                {1, 0, 0}};
    return mul(start, power(base, n - 3))[0][0];
}
// ===== 提交区2结束 =====

int main() {
    int n;
    cin >> n;
    cout << numTilings(n) << "\n";
    assert(numTilings(n) == numTilings2(n));  // 两种写法对一对
    return 0;
}
