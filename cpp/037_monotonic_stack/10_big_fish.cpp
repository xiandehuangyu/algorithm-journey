// 一排鱼，给出体重。每一轮，每条鱼都吃掉右边离自己最近的、比自己小的那条，所有的鱼同时进行
// （所以一条鱼可能在吃别人的同时，也被别人吃掉）。多少轮之后，鱼的数量不再变化
// 力扣的说法是：每一轮，删掉所有比左边相邻的数小的数。两种说法，每一轮消失的鱼是一样的
// 对应原库：class053/Code03_BigFishEatSmallFish.java
// 测试链接：https://www.nowcoder.com/practice/77199defc4b74b24b8ebf6244e1793de
//           https://leetcode.cn/problems/steps-to-make-array-non-decreasing/
//
// 输入：第一行 n；第二行 n 个整数（1 <= n <= 1e5，1 <= 体重 <= 1e9）
// 输出：轮数
// 样例输入：
// 8
// 8 3 1 5 6 7 2 4
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int totalSteps(vector<int>& a) {
    int n = a.size(), top_ = 0, ans = 0;
    // 栈里是 {体重, 这条鱼一共吃几轮}。从右往左处理，从栈底到栈顶体重越来越小（可以相等）
    vector<pair<int, int>> stk(n);
    for (int i = n - 1; i >= 0; i--) {
        int turn = 0;  // 目前为止，用了几轮
        while (top_ && stk[top_ - 1].first < a[i]) {
            // 吃掉栈顶这条鱼，要多花一轮，所以是 turn + 1。
            // 但是它自己还要吃 second 轮，才能把它和下一条大鱼之间的都吃完。它被吃掉之后，由 i 接着吃，进度不变。
            // 两件事是同时进行的，所以取较大的，不是相加
            turn = max(turn + 1, stk[--top_].second);
        }
        stk[top_++] = {a[i], turn};
        ans = max(ans, turn);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n) {
        vector<int> a(n);
        for (int& x : a) cin >> x;
        cout << totalSteps(a) << "\n";
    }
    return 0;
}
