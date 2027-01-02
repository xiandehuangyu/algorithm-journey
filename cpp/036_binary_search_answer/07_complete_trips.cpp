// 第 i 辆公交车，跑完一趟要 time[i] 的时间，跑完马上开始下一趟，各跑各的。
// 所有的车一共要跑完至少 totalTrips 趟，最少要多少时间
// 对应原库：class051/Code06_WaitingTime2.java
// 测试链接：https://leetcode.cn/problems/minimum-time-to-complete-trips/
//
// 输入：第一行 n totalTrips；第二行 n 个整数（1 <= n <= 1e5，1 <= time[i], totalTrips <= 1e7）
// 输出：最少的时间
// 样例输入：
// 3 5
// 1 2 3
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
long long minimumTime(vector<int>& time, int totalTrips) {
    // 上界：只靠最快的那一辆来跑。最大是 1e7 * 1e7 = 1e14，要用 long long
    long long l = 1, r = (long long)*min_element(time.begin(), time.end()) * totalTrips, ans = r;
    while (l <= r) {
        long long m = l + (r - l) / 2, cnt = 0;
        // 这里数的是"跑完的"，不加 1。06_waiting_time.cpp 数的是"开始的"，要加 1
        // m 不超过上界，所以每辆车都不会超过 totalTrips 趟，cnt 最大是 1e5 * 1e7 = 1e12，要用 long long
        for (int x : time) cnt += m / x;
        if (cnt >= totalTrips) ans = m, r = m - 1;
        else l = m + 1;
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, t;
    cin >> n >> t;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << minimumTime(a, t) << "\n";
    return 0;
}
