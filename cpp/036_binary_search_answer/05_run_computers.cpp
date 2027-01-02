// 有 n 台电脑和一些电池，第 i 块电池能让一台电脑运行 batteries[i] 分钟。
// 随时可以换电池，不花时间，但是一块电池同一时刻只能给一台电脑用，不能充电。
// 要让 n 台电脑同时运行，最多能运行多少分钟
// 对应原库：class051/Code05_MaximumRunningTimeOfNComputers.java
// 测试链接：https://leetcode.cn/problems/maximum-running-time-of-n-computers/
//
// 输入：第一行 n m，电脑的台数、电池的块数；第二行 m 个整数（1 <= n <= m <= 1e5，1 <= 电量 <= 1e9）
// 输出：最多运行多少分钟
// 样例输入：
// 2 3
// 3 3 3
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
long long maxRunTime(int n, vector<int>& batteries) {
    // 所有电量平均分给 n 台，是不可能超过的上界。总电量最大 1e5 * 1e9 = 1e14，要用 long long
    long long l = 0, r = accumulate(batteries.begin(), batteries.end(), 0LL) / n, ans = 0;
    while (l <= r) {
        long long m = l + (r - l) / 2, sum = 0;
        // 要运行 m 分钟，一块电池最多只能用上 m 分钟，因为它同一时刻只能给一台电脑用，多出来的电没有用。
        // 能用上的电量加起来，够 n 台用 m 分钟，就一定能排出来（怎么排，见讲解里的"接起来，再切开"）
        for (int x : batteries) sum += min<long long>(x, m);
        if (sum >= n * m) ans = m, l = m + 1;  // n * m 不超过总电量，不会溢出
        else r = m - 1;
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> a(m);
    for (int& x : a) cin >> x;
    cout << maxRunTime(n, a) << "\n";
    return 0;
}
