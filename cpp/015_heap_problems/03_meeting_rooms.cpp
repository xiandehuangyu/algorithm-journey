// 会议室 II、将区间分为最少组数：最多线段重合问题的两个变形（priority_queue 版本）
// 对应原库：class027/Code02_MaxCover.java 的 minMeetingRooms、minGroups 部分
// 测试链接：
//   https://leetcode.cn/problems/meeting-rooms-ii/ （会员题）
//   https://leetcode.cn/problems/divide-intervals-into-minimum-number-of-groups/
//
// 输入：第一行 n，接下来 n 行每行 开始 结束
// 输出：两行，依次是 minMeetingRooms、minGroups 的结果
// 样例输入：
// 3
// 1 4
// 4 5
// 2 3
// 样例输出：
// 2
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始（两道题分别提交对应的函数） =====

// 需要多少间会议室 = 同一时刻最多有多少场会在开 = 最多线段重合数
int minMeetingRooms(vector<vector<int>>& meeting) {
    sort(meeting.begin(), meeting.end());  // vector 默认按字典序比，先比开始时间
    priority_queue<int, vector<int>, greater<int>> heap;  // 小根堆，堆顶是最早结束的会
    int ans = 0;
    for (auto& m : meeting) {
        // 上一场 4 点结束，下一场 4 点开始，可以共用一间，所以用 <=
        while (!heap.empty() && heap.top() <= m[0]) heap.pop();
        heap.push(m[1]);
        ans = max(ans, (int)heap.size());
    }
    return ans;
}

// 组内区间互不相交，问最少分几组。同样等于最多重合数，
// 唯一的区别：这道题规定 [1,4] 和 [4,5] 有公共点 4，算相交
int minGroups(vector<vector<int>>& meeting) {
    sort(meeting.begin(), meeting.end());
    priority_queue<int, vector<int>, greater<int>> heap;
    int ans = 0;
    for (auto& m : meeting) {
        // 端点相接也算相交，所以只能踢掉"严格更早结束"的，用 <
        while (!heap.empty() && heap.top() < m[0]) heap.pop();
        heap.push(m[1]);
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
    for (auto& x : a) cin >> x[0] >> x[1];
    cout << minMeetingRooms(a) << "\n" << minGroups(a) << "\n";
    return 0;
}
