// 一些会议，每个从某一天开始，到某一天结束。选其中任意一天去，就算参加了。每天只能去一个，最多参加几个
// 对应原库：class090/Code04_MeetingOneDay.java
// 测试链接：https://leetcode.cn/problems/maximum-number-of-events-that-can-be-attended/
//
// 输入：第一行 n，接下来 n 行，每行是开始和结束的日子
// 输出：最多参加几个
// 样例输入：
// 4
// 1 4
// 1 1
// 2 2
// 1 3
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxEvents(vector<vector<int>>& events) {
    sort(events.begin(), events.end());  // 按开始的日子
    priority_queue<int, vector<int>, greater<int>> heap;  // 已经开始、还没有参加的，哪天结束，早的在上面
    int n = events.size(), i = 0, ans = 0;
    for (int day = 1; i < n || !heap.empty(); day++) {
        while (i < n && events[i][0] == day) heap.push(events[i++][1]);  // 今天开始的
        while (!heap.empty() && heap.top() < day) heap.pop();            // 已经结束的，来不及了
        if (!heap.empty()) {  // 今天去最快要结束的那个，别的以后还有机会
            heap.pop();
            ans++;
        }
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
    cout << maxEvents(a) << "\n";
    return 0;
}
