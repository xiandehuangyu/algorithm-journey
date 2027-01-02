// 给一个 n 行 n 列的矩阵 A，求 A 的 k 次方，每个数都对 10^9+7 取余
// 对应原库：class098/Code02_BigShow.java（原库是演示矩阵怎么乘，没有给题。这道题正好能用）
// 测试链接：https://www.luogu.com.cn/problem/P3390
//
// 输入：第一行 n k（n <= 100，0 <= k <= 10^12）；接下来 n 行，每行 n 个数，绝对值不超过 1000
// 输出：n 行，每行 n 个数
// 样例输入：
// 2 5
// 1 1
// 1 0
// 样例输出：
// 8 5
// 5 3

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<vector<ll>> Mat;
const ll MOD = 1e9 + 7;

// a 的列数，要等于 b 的行数。乘出来的行数和 a 一样，列数和 b 一样
Mat mul(const Mat& a, const Mat& b) {
    int n = a.size(), k = b.size(), m = b[0].size();
    Mat c(n, vector<ll>(m));
    // 从 i 先到中间的 x，再从 x 到 j：乘起来，加到 c[i][j] 里。
    // 把 j 放在最里面，是因为 b[x][j] 这样是挨着往后读的，比 j 放外面快
    for (int i = 0; i < n; i++)
        for (int x = 0; x < k; x++)
            for (int j = 0; j < m; j++) c[i][j] = (c[i][j] + a[i][x] * b[x][j]) % MOD;
    return c;
}

// 和数字的快速幂一模一样，只是把"乘"换成了 mul
Mat power(Mat a, ll p) {
    int n = a.size();
    // 单位矩阵：斜着的一条线是 1，别的是 0。谁和它乘都不变，就像数字里的 1
    Mat ans(n, vector<ll>(n));
    for (int i = 0; i < n; i++) ans[i][i] = 1;
    for (; p > 0; p >>= 1) {
        if (p & 1) ans = mul(ans, a);
        a = mul(a, a);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n, k;
    cin >> n >> k;
    Mat a(n, vector<ll>(n));
    for (auto& row : a)
        for (ll& x : row) {
            cin >> x;
            x = (x + MOD) % MOD;  // 可能是负数，先变成 0 到 MOD - 1 之间的数
        }
    for (auto& row : power(a, k)) {
        for (ll x : row) cout << x << " ";
        cout << "\n";
    }
    return 0;
}
