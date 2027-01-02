// 一个信封的宽和高，都比另一个小，才能放进去（不能旋转）。最多能套几层
// 对应原库：class072/Code02_RussianDollEnvelopes.java
// 测试链接：https://leetcode.cn/problems/russian-doll-envelopes/
//
// 输入：第一行 n，接下来 n 行，每行一个信封的宽和高
// 输出：最多几层
// 样例输入：
// 4
// 5 4
// 6 4
// 6 7
// 2 3
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxEnvelopes(vector<vector<int>>& envelopes) {
    // 宽从小到大。宽一样的，高从大到小：这样，宽一样的信封，高是递减的，不可能选到两个
    sort(envelopes.begin(), envelopes.end(), [](const vector<int>& a, const vector<int>& b) {
        return a[0] != b[0] ? a[0] < b[0] : a[1] > b[1];
    });
    vector<int> ends;  // 宽已经排好了，只看高，求最长递增子序列
    for (auto& e : envelopes) {
        int p = lower_bound(ends.begin(), ends.end(), e[1]) - ends.begin();
        if (p == (int)ends.size()) ends.push_back(e[1]);
        else ends[p] = e[1];
    }
    return ends.size();
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> envelopes(n, vector<int>(2));
    for (auto& e : envelopes) cin >> e[0] >> e[1];
    cout << maxEnvelopes(envelopes) << "\n";
    return 0;
}
