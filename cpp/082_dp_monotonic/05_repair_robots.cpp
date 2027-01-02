// 一条直线上有一些坏的机器人，和一些工厂，每个工厂最多修几个是固定的。每个机器人去一个工厂，一共最少走多远。一定修得完
// 对应原库：class130/Code05_MinimumTotalDistanceTraveled.java
// 测试链接：https://leetcode.cn/problems/minimum-total-distance-traveled/
//
// 输入：第一行 m n；第二行 m 个机器人的位置；接着 n 行，每个工厂的位置和最多修几个。m 和 n 最大 100，位置是 -10 亿到 10 亿
// 输出：一共最少走多远
// 样例输入：
// 3 2
// 0 4 6
// 2 2
// 6 2
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
long long minimumTotalDistance(vector<int>& robot, vector<vector<int>>& factory) {
    // 都从左到右排好。机器人和工厂的线不会交叉，所以每个工厂修的，是连着的一段
    sort(robot.begin(), robot.end());
    sort(factory.begin(), factory.end());
    int m = robot.size();
    // f[j]：前面的工厂，修前 j 个机器人，最少走多远。g 是加上这个工厂以后。修不完的，是 10 的 15 次方
    vector<long long> f(m + 1, 1e15), g(m + 1), s(m + 1);
    f[0] = 0;
    vector<int> q(m + 1);  // 单调队列，存前面的工厂修了几个。从头到尾，val 越来越大
    // 这个工厂修第 k + 1 到第 j 个，一共 f[k] + (s[j] - s[k])。和 k 有关的放在一起，就是它
    auto val = [&](int k) { return f[k] - s[k]; };
    for (auto& x : factory) {
        // s[j]：前 j 个机器人都来这个工厂，要走多远
        for (int j = 1; j <= m; j++) s[j] = s[j - 1] + abs(robot[j - 1] - x[0]);
        int h = 0, t = 0;
        for (int j = 0; j <= m; j++) {
            // 最多修 x[1] 个，所以 k 从 j - x[1] 到 j。k 是 j，就是一个都不修
            while (h < t && val(q[t - 1]) >= val(j)) t--;
            q[t++] = j;
            if (q[h] < j - x[1]) h++;
            g[j] = val(q[h]) + s[j];
        }
        swap(f, g);
    }
    return f[m];
}
// ===== 提交区结束 =====

int main() {
    int m, n;
    cin >> m >> n;
    vector<int> robot(m);
    for (int& x : robot) cin >> x;
    vector<vector<int>> factory(n, vector<int>(2));
    for (auto& x : factory) cin >> x[0] >> x[1];
    cout << minimumTotalDistance(robot, factory) << "\n";
    return 0;
}
