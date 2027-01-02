// n 个项目，每个有利润，还要求手里至少有多少本钱才能做。做完得到利润，本钱不会少。最多做 k 个，最后手里最多有多少
// 对应原库：class090/Code05_IPO.java
// 测试链接：https://leetcode.cn/problems/ipo/
//
// 输入：第一行 n k w（w 是一开始有多少），第二行是每个项目的利润，第三行是需要的本钱
// 输出：最后最多有多少
// 样例输入：
// 3 2 0
// 1 2 3
// 0 1 1
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
    int n = profits.size(), i = 0;
    vector<pair<int, int>> a;  // 需要的本钱、利润
    for (int j = 0; j < n; j++) a.push_back({capital[j], profits[j]});
    sort(a.begin(), a.end());  // 需要的本钱少的在前面
    priority_queue<int> heap;  // 本钱够、还没有做的项目，利润大的在上面
    while (k--) {
        // 手里的钱只会变多，所以现在够的，以后也一直够，放进去就不用再管
        while (i < n && a[i].first <= w) heap.push(a[i++].second);
        if (heap.empty()) break;  // 一个都做不了，钱也不会再变多
        w += heap.top();
        heap.pop();
    }
    return w;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k, w;
    cin >> n >> k >> w;
    vector<int> p(n), c(n);
    for (int& x : p) cin >> x;
    for (int& x : c) cin >> x;
    cout << findMaximizedCapital(k, w, p, c) << "\n";
    return 0;
}
