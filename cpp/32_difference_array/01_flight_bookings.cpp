// n 个航班，每条预订是 [first, last, seats]：从 first 号到 last 号，每个航班都订了 seats 个座位。求每个航班一共订了多少
// 对应原库：class047/Code01_CorporateFlightBookings.java
// 测试链接：https://leetcode.cn/problems/corporate-flight-bookings/
//
// 输入：第一行 n m；接下来 m 行，每行 first last seats（1 <= n, m <= 2e4，seats <= 1e4）
// 输出：一行 n 个数
// 样例输入：
// 5 3
// 1 2 10
// 2 3 20
// 2 5 25
// 样例输出：
// 10 55 45 25 25

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> corpFlightBookings(vector<vector<int>>& bookings, int n) {
    // d[i]：第 i 个比第 i - 1 个多多少。
    // 要用到 1 到 n + 1，所以开 n + 2。last 是 n 时，last + 1 是 n + 1，多开一格就不用特判
    vector<int> d(n + 2);
    for (auto& b : bookings) {
        d[b[0]] += b[2];      // 从 first 开始，都多了 seats
        d[b[1] + 1] -= b[2];  // 从 last + 1 开始，恢复原样
    }
    vector<int> ans(n);
    int cur = 0;  // 一边累加，一边就是答案。最大 2e4 * 1e4 = 2e8，int 够用
    for (int i = 1; i <= n; i++) {
        cur += d[i];
        ans[i - 1] = cur;
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> b(m, vector<int>(3));
    for (auto& v : b) cin >> v[0] >> v[1] >> v[2];
    for (int x : corpFlightBookings(b, n)) cout << x << " ";
    cout << "\n";
    return 0;
}
