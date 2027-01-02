// 每个班有多少人能通过、一共多少人。再来 m 个一定能通过的人，每人安排到一个班，各班通过率的平均值最大是多少
// 对应原库：class094/Code03_MaximumAveragePassRatio.java
// 测试链接：https://leetcode.cn/problems/maximum-average-pass-ratio/
//
// 输入：第一行 n m，接下来 n 行，每行是能通过的人数、总人数
// 输出：最大的平均通过率，保留 5 位小数
// 样例输入：
// 3 2
// 1 2
// 3 5
// 2 2
// 样例输出：
// 0.78333

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
double maxAverageRatio(vector<vector<int>>& classes, int extraStudents) {
    // 有 a 个人通过，一共 b 个人。再来一个人，通过率提高多少
    auto gain = [](int a, int b) { return (a + 1.0) / (b + 1) - 1.0 * a / b; };
    priority_queue<tuple<double, int, int>> heap;  // (提高多少, 通过的, 一共的)，提高多的在上面
    for (auto& c : classes) heap.push({gain(c[0], c[1]), c[0], c[1]});
    while (extraStudents--) {  // 一个人一个人地安排，每次去提高最多的班
        auto [g, a, b] = heap.top();
        heap.pop();
        heap.push({gain(a + 1, b + 1), a + 1, b + 1});
    }
    double sum = 0;
    while (!heap.empty()) {
        auto [g, a, b] = heap.top();
        heap.pop();
        sum += 1.0 * a / b;
    }
    return sum / classes.size();
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> a(n, vector<int>(2));
    for (auto& c : a) cin >> c[0] >> c[1];
    cout << fixed << setprecision(5) << maxAverageRatio(a, m) << "\n";
    return 0;
}
