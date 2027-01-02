// 每天的记录是 A 缺勤、L 迟到、P 到场。缺勤不到 2 次，而且没有连续 3 天迟到，就能得奖。
// 长度为 n 的记录，有几种能得奖？对 10^9+7 取余
// 对应原库：class098/Code07_StudentAttendanceRecordII.java
// 测试链接：https://leetcode.cn/problems/student-attendance-record-ii/
//
// 输入：n（1 <= n <= 10^5）
// 输出：能得奖的记录有几种
// 样例输入：
// 2
// 样例输出：
// 8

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

int checkRecord(int n) {
    // 状态编号 = 缺勤次数 × 3 + 结尾连续迟到了几天，一共 2 × 3 = 6 种
    Mat base(6, vector<ll>(6));
    for (int absent = 0; absent < 2; absent++)
        for (int late = 0; late < 3; late++) {
            int from = absent * 3 + late;
            base[from][absent * 3]++;                 // 今天到场：连续迟到断了，变成 0 天
            if (late < 2) base[from][from + 1]++;     // 今天迟到：连续迟到多 1 天，最多到 2 天
            if (absent == 0) base[from][3]++;         // 今天缺勤：缺勤变成 1 次，连续迟到也断了
        }
    // 一天都没过的时候，没有缺勤，也没有迟到，就是 0 号状态，有 1 种。走 n 步
    Mat start = {{1, 0, 0, 0, 0, 0}};
    Mat end = mul(start, power(base, n));
    ll sum = 0;
    for (ll x : end[0]) sum += x;  // 6 种状态都能得奖，全部加起来
    return sum % MOD;
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    cout << checkRecord(n) << "\n";
    return 0;
}
