// 每天的工作小时数，大于 8 小时是劳累的一天。求最长的一段连续的日子，劳累的天数严格大于不劳累的天数
// 对应原库：class046/Code05_LongestWellPerformingInterval.java
// 测试链接：https://leetcode.cn/problems/longest-well-performing-interval/
//
// 输入：第一行 n；第二行 n 个整数（1 <= n <= 1e4）
// 输出：最长的长度，没有就是 0
// 样例输入：
// 7
// 9 9 6 0 6 6 9
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int longestWPI(vector<int>& hours) {
    unordered_map<int, int> first;  // 每个前缀和最早出现的位置
    int ans = 0, sum = 0;
    for (int i = 1; i <= (int)hours.size(); i++) {
        sum += hours[i - 1] > 8 ? 1 : -1;  // 劳累看成 1，不劳累看成 -1，要求的就是和大于 0
        if (sum > 0) {
            ans = i;  // 从第一天到现在，整段都符合，不可能更长了
        } else {
            // 要找比 sum 小的前缀和里，出现得最早的。只需要找 sum - 1：
            // 前缀和每次只变化 1，从 0 开始往下走，要走到 sum - 2，必须先经过 sum - 1，所以 sum - 1 一定更早
            auto it = first.find(sum - 1);
            if (it != first.end()) ans = max(ans, i - it->second);
        }
        first.emplace(sum, i);
        // 这里不需要 first[0] = 0：查的都是 sum - 1，此时 sum <= 0，查的一定是负数，用不到 0
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << longestWPI(a) << "\n";
    return 0;
}
