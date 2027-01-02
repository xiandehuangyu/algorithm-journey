// 一些会议，每个有开始和结束的时间。同一间会议室，同时只能开一个会。最少要几间会议室
// 对应原库：class089/Code04_MeetingRoomsII.java
// 测试链接：https://leetcode.cn/problems/meeting-rooms-ii/ （会员题）
//
// 输入：第一行 n，接下来 n 行，每行是开始和结束的时间
// 输出：最少要几间
// 样例输入：
// 3
// 0 30
// 5 10
// 15 20
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minMeetingRooms(vector<vector<int>>& intervals) {
    sort(intervals.begin(), intervals.end());  // 按开始的时间，一个一个来
    priority_queue<int, vector<int>, greater<int>> heap;  // 正在开的会议，几点结束，早的在上面
    int ans = 0;
    for (auto& t : intervals) {
        while (!heap.empty() && heap.top() <= t[0]) heap.pop();  // 已经结束的，会议室空出来了
        heap.push(t[1]);
        ans = max(ans, (int)heap.size());
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> a(n, vector<int>(2));
    for (auto& t : a) cin >> t[0] >> t[1];
    cout << minMeetingRooms(a) << "\n";
    return 0;
}
