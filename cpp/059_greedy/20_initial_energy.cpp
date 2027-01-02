// 每个任务，要有 minimum 的能量才能开始，做完花掉 actual。顺序自己定，一开始最少要有多少能量，才能全部做完
// 对应原库：class091/Code05_MinimalBatteryPower.java
// 测试链接：https://leetcode.cn/problems/minimum-initial-energy-to-finish-tasks/
//
// 输入：第一行 n，接下来 n 行，每行是花掉多少、有多少才能开始
// 输出：最少多少能量
// 样例输入：
// 3
// 5 6
// 2 10
// 3 5
// 样例输出：
// 11

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minimumEffort(vector<vector<int>>& tasks) {
    // 差（门槛 - 花掉的）越大的，越要先做。这里倒着推，从最后做的开始，所以差小的排前面
    sort(tasks.begin(), tasks.end(), [](const vector<int>& a, const vector<int>& b) {
        return a[1] - a[0] < b[1] - b[0];
    });
    int need = 0;  // 做后面的那些任务，要有多少能量
    for (auto& t : tasks) need = max(need + t[0], t[1]);  // 做完这个还要剩 need，而且要过得了它的门槛
    return need;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> a(n, vector<int>(2));
    for (auto& t : a) cin >> t[0] >> t[1];
    cout << minimumEffort(a) << "\n";
    return 0;
}
