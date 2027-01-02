// 一些课，每门要连续上几天，最晚哪天要上完。同时只能上一门，从第 1 天开始，最多能上几门
// 对应原库：class089/Code05_CourseScheduleIII.java
// 测试链接：https://leetcode.cn/problems/course-schedule-iii/
//
// 输入：第一行 n，接下来 n 行，每行是要上几天、最晚第几天上完
// 输出：最多几门
// 样例输入：
// 3
// 5 5
// 4 6
// 2 6
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int scheduleCourse(vector<vector<int>>& courses) {
    // 先上最急的，所以按最晚哪天上完排序
    sort(courses.begin(), courses.end(), [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
    priority_queue<int> heap;  // 选了的课，各要几天，长的在上面
    int time = 0;              // 选了的课，一共要几天
    for (auto& c : courses) {
        heap.push(c[0]);  // 先选上再说
        time += c[0];
        if (time > c[1]) {  // 来不及，就从选了的里面（包括这一门），去掉最长的
            time -= heap.top();
            heap.pop();
        }
    }
    return heap.size();
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> a(n, vector<int>(2));
    for (auto& t : a) cin >> t[0] >> t[1];
    cout << scheduleCourse(a) << "\n";
    return 0;
}
