// 有一些区间，每个区间从 l 到 r，长度是 r - l + 1。再给一些位置，对每个位置，问包着它的区间里，最短的有多长。没有就是 -1
// 对应原库：class115/Code01_MinimumIntervalQuery1.java、class115/Code01_MinimumIntervalQuery2.java
// 测试链接：https://leetcode.cn/problems/minimum-interval-to-include-each-query/
//
// 输入：第一行 n 和 m（最大都是 100000）；下面 n 行，每行一个区间；最后一行 m 个位置
// 输出：一行 m 个数，按位置给的顺序
// 样例输入：
// 5 4
// 1 4
// 2 4
// 3 6
// 6 6
// 9 9
// 6 2 7 3
// 样例输出：
// 1 3 -1 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> minInterval(vector<vector<int>>& a, vector<int>& q) {
    sort(a.begin(), a.end());  // 按开头从小到大
    vector<int> id(q.size()), ans(q.size(), -1);
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int x, int y) { return q[x] < q[y]; });  // 位置也从小到大，id 记着它原来是第几个
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> h;    // (长度, 在哪里结束)，最短的在最上面
    size_t j = 0;
    for (int i : id) {
        int x = q[i];  // 竖线走到了 x
        // 已经开始的，全部放进来
        for (; j < a.size() && a[j][0] <= x; j++) h.push({a[j][1] - a[j][0] + 1, a[j][1]});
        // 最上面的如果已经结束了，以后也用不到，扔掉
        // 下面可能还有结束了的，不用管。它不在最上面，就不会影响答案，等它到了最上面再扔
        while (!h.empty() && h.top().second < x) h.pop();
        if (!h.empty()) ans[i] = h.top().first;
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> a(n, vector<int>(2));
    for (auto& p : a) cin >> p[0] >> p[1];
    vector<int> q(m);
    for (int& x : q) cin >> x;
    for (int x : minInterval(a, q)) cout << x << " ";
    cout << "\n";
    return 0;
}
