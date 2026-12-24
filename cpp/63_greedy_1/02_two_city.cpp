// 2n 个人去面试，每个人去 a 市、去 b 市的费用不一样。每个城市正好去 n 个人，最少花多少
// 对应原库：class089/Code02_TwoCityScheduling.java
// 测试链接：https://leetcode.cn/problems/two-city-scheduling/
//
// 输入：第一行是人数，接下来每行是一个人去 a 市、去 b 市的费用
// 输出：最少花多少
// 样例输入：
// 4
// 10 20
// 30 200
// 400 50
// 30 20
// 样例输出：
// 110

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int twoCitySchedCost(vector<vector<int>>& costs) {
    int n = costs.size(), ans = 0;
    vector<int> diff;  // 每个人从 a 改去 b，要多花多少。负的就是省钱
    for (auto& c : costs) {
        ans += c[0];  // 先让所有人都去 a
        diff.push_back(c[1] - c[0]);
    }
    sort(diff.begin(), diff.end());
    for (int i = 0; i < n / 2; i++) ans += diff[i];  // 一半的人要改去 b，选多花得最少的
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> a(n, vector<int>(2));
    for (auto& c : a) cin >> c[0] >> c[1];
    cout << twoCitySchedCost(a) << "\n";
    return 0;
}
