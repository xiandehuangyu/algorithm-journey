// 长度为 n 的字符串，只能用 a e i o u，而且谁后面能接谁有规定。一共有几个？对 10^9+7 取余
// a 后面只能接 e；e 后面只能接 a i；i 后面不能接 i；o 后面只能接 i u；u 后面只能接 a
// 对应原库：class098/Code06_CountVowelsPermutation.java
// 测试链接：https://leetcode.cn/problems/count-vowels-permutation/
//
// 输入：n（1 <= n <= 20000）
// 输出：字符串的个数
// 样例输入：
// 5
// 样例输出：
// 68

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

int countVowelPermutation(int n) {
    // 长度是 1 的时候，用 a e i o u 结尾的，各有 1 个
    Mat start = {{1, 1, 1, 1, 1}};
    // 第 i 行第 j 列是 1，表示第 i 个字母后面，可以接第 j 个字母。照着题目一行一行抄就行
    Mat base = {{0, 1, 0, 0, 0},   // a 后面：e
                {1, 0, 1, 0, 0},   // e 后面：a i
                {1, 1, 0, 1, 1},   // i 后面：a e o u
                {0, 0, 1, 0, 1},   // o 后面：i u
                {1, 0, 0, 0, 0}};  // u 后面：a
    Mat end = mul(start, power(base, n - 1));  // 先存下来，不要直接写进下面的 for，见 README 的"出错了怎么查"
    ll sum = 0;
    for (ll x : end[0]) sum += x;  // 用哪个字母结尾都可以，全部加起来
    return sum % MOD;
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    cout << countVowelPermutation(n) << "\n";
    return 0;
}
