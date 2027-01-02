// 雇 k 个人。每人有工作质量，和最少要多少工资。同一组里，工资要和质量成正比，而且每人都不能少于他的最低工资。最少花多少钱
// 对应原库：class094/Code04_MinimumCostToHireWorkers.java
// 测试链接：https://leetcode.cn/problems/minimum-cost-to-hire-k-workers/
//
// 输入：第一行 n k，第二行 n 个质量，第三行 n 个最低工资
// 输出：最少花多少，保留 5 位小数
// 样例输入：
// 3 2
// 10 20 5
// 70 50 30
// 样例输出：
// 105.00000

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
double mincostToHireWorkers(vector<int>& quality, vector<int>& wage, int k) {
    vector<pair<double, int>> p;  // (单价：每 1 份质量最少要多少钱, 质量)
    for (int i = 0; i < (int)quality.size(); i++) p.push_back({1.0 * wage[i] / quality[i], quality[i]});
    sort(p.begin(), p.end());  // 单价从小到大。一组人的单价要一样，所以由单价最高的那个人决定
    priority_queue<int> heap;  // 选中的人的质量，大的在上面，只留最小的 k 个
    int sum = 0;               // 选中的人，质量加起来
    double ans = 1e18;
    for (auto [price, q] : p) {  // 这一组的单价是 price，前面的人都可以选，要选质量最小的 k 个
        heap.push(q);
        sum += q;
        if ((int)heap.size() > k) {
            sum -= heap.top();
            heap.pop();
        }
        if ((int)heap.size() == k) ans = min(ans, sum * price);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> q(n), w(n);
    for (int& x : q) cin >> x;
    for (int& x : w) cin >> x;
    cout << fixed << setprecision(5) << mincostToHireWorkers(q, w, k) << "\n";
    return 0;
}
