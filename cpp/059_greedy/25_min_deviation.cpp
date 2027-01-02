// 每个数可以改很多次：是偶数就除以 2，是奇数就乘 2。改完以后，最大的数减最小的数，最小能是多少
// 对应原库：class092/Code01_MinimizeDeviation.java
// 测试链接：https://leetcode.cn/problems/minimize-deviation-in-array/
//
// 输入：第一行 n，第二行 n 个数
// 输出：最小的差
// 样例输入：
// 5
// 4 1 5 20 3
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minimumDeviation(vector<int>& nums) {
    priority_queue<int> heap;  // 大的在上面
    int mn = INT_MAX;
    for (int x : nums) {
        if (x % 2) x *= 2;  // 奇数只能乘一次 2，先都乘上。这样每个数都是它能变成的最大的，以后只会变小
        heap.push(x);
        mn = min(mn, x);
    }
    int ans = INT_MAX;
    while (true) {
        int x = heap.top();  // 最大的
        heap.pop();
        ans = min(ans, x - mn);
        if (x % 2) return ans;  // 最大的已经不能再小了，后面不可能更好
        heap.push(x / 2);       // 想更小，只能让最大的变小
        mn = min(mn, x / 2);
    }
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << minimumDeviation(a) << "\n";
    return 0;
}
