// n 个会议，每个有开始时间、结束时间、价值。同一时间只能参加一个，最多参加 k 个，最多得到多少价值
// 对应原库：class129/Code01_MaximumNumberOfEvents.java
// 测试链接：https://leetcode.cn/problems/maximum-number-of-events-that-can-be-attended-ii/
//
// 输入：第一行 n k；接着 n 行，每行 开始时间 结束时间 价值。结束的那一天，不能参加别的会议。n * k 最大 100 万
// 输出：最多得到多少价值
// 样例输入：
// 4 2
// 1 2 4
// 2 3 6
// 3 4 5
// 5 5 1
// 样例输出：
// 9

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxValue(vector<vector<int>>& events, int k) {
    int n = events.size();
    // 按结束时间排好，再把结束时间单独存下来，等一下要二分
    sort(events.begin(), events.end(), [](auto& a, auto& b) { return a[1] < b[1]; });
    vector<int> ends;
    for (auto& e : events) ends.push_back(e[1]);
    // f[i][j]：只看前 i 个会议，最多参加 j 个，最多得到多少
    // n * k 最大 100 万，k 又不超过 n，所以最多参加 1000 个，一共不超过 10 亿，int 放得下
    vector<vector<int>> f(n + 1, vector<int>(k + 1));
    for (int i = 1; i <= n; i++) {
        int start = events[i - 1][0], value = events[i - 1][2];
        // 有 l 个会议，在这个会议开始以前就结束了，就是最前面的 l 个
        int l = lower_bound(ends.begin(), ends.end(), start) - ends.begin();
        for (int j = 1; j <= k; j++) f[i][j] = max(f[i - 1][j], f[l][j - 1] + value);  // 不参加，参加
    }
    return f[n][k];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<vector<int>> e(n, vector<int>(3));
    for (auto& v : e) cin >> v[0] >> v[1] >> v[2];
    cout << maxValue(e, k) << "\n";
    return 0;
}
