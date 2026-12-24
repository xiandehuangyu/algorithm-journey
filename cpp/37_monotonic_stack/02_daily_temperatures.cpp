// 给出每天的温度，对每一天，求再过几天才会有更高的温度。以后都没有更高的，就是 0
// 对应原库：class052/Code02_DailyTemperatures.java
// 测试链接：https://leetcode.cn/problems/daily-temperatures/
//
// 输入：第一行 n；第二行 n 个整数（1 <= n <= 1e5，30 <= 温度 <= 100）
// 输出：一行 n 个数
// 样例输入：
// 8
// 73 74 75 71 69 72 76 73
// 样例输出：
// 1 1 4 2 1 1 0 0

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> dailyTemperatures(vector<int>& t) {
    int n = t.size(), top_ = 0;
    vector<int> ans(n), stk(n);  // 栈里是还没有等到更高温度的日子，从栈底到栈顶，温度越来越低（可以相等）
    for (int i = 0; i < n; i++) {
        // 必须是 <，不能是 <=。题目要的是"更高"，温度相等时，那一天还要继续等
        while (top_ && t[stk[top_ - 1]] < t[i]) {
            int j = stk[--top_];
            ans[j] = i - j;
        }
        stk[top_++] = i;
    }
    return ans;  // 留在栈里的，以后没有更高的，ans 一开始就是 0，不用处理
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<int> ans = dailyTemperatures(a);
    for (int i = 0; i < n; i++) cout << ans[i] << " \n"[i == n - 1];
    return 0;
}
