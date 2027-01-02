// 一些会议，每个有开始和结束的时间。至少去掉几个，剩下的才能互相不重叠
// 对应原库：class090/Code03_MeetingMonopoly1.java
// 测试链接：https://leetcode.cn/problems/non-overlapping-intervals/
//
// 输入：第一行 n，接下来 n 行，每行是开始和结束的时间
// 输出：至少去掉几个
// 样例输入：
// 4
// 1 2
// 2 3
// 3 4
// 1 3
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int eraseOverlapIntervals(vector<vector<int>>& intervals) {
    // 先看结束得早的：它留给后面的时间最多
    sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
    int keep = 0, now = INT_MIN;  // 留下了几个；最后留下的那个，几点结束。时间可能是负的，所以从最小的开始
    for (auto& t : intervals)
        if (t[0] >= now) {
            keep++;
            now = t[1];
        }
    return intervals.size() - keep;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> a(n, vector<int>(2));
    for (auto& t : a) cin >> t[0] >> t[1];
    cout << eraseOverlapIntervals(a) << "\n";
    return 0;
}
