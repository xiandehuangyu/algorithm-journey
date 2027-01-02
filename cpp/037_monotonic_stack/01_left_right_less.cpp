// 对每个位置 i，求左边离它最近的、比 a[i] 小的位置，和右边离它最近的、比 a[i] 小的位置。没有就是 -1。可能有重复的数
// 对应原库：class052/Code01_LeftRightLess.java
// 测试链接：https://www.nowcoder.com/practice/2a2c00e7a88a498693568cef63a4b7bb
//
// 输入：第一行 n；第二行 n 个整数（1 <= n <= 1e6）
// 输出：n 行，每行两个下标，左边的、右边的（下标从 0 开始）
// 样例输入：
// 7
// 3 4 1 5 6 2 7
// 样例输出：
// -1 2
// 0 2
// -1 -1
// 2 5
// 3 5
// 2 -1
// 5 -1

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;
int n, a[N], L[N], R[N];
int stk[N], top_;  // 单调栈，存的是下标。从栈底到栈顶，对应的数越来越大（可以相等）

void solve() {
    top_ = 0;
    fill(R, R + n, -1);  // 最后还留在栈里的，右边都没有更小的
    for (int i = 0; i < n; i++) {
        // a[i] 比栈顶小，它就是栈顶右边第一个更小的。为什么是第一个：如果更早就有，栈顶那时候已经被弹出了
        while (top_ && a[stk[top_ - 1]] > a[i]) R[stk[--top_]] = i;
        // 弹完之后，栈顶 <= a[i]。小于，就是左边最近的更小的；
        // 等于，不是要找的，但是它和 a[i] 一样大，它的答案就是 i 的答案，直接抄过来
        if (!top_) L[i] = -1;
        else if (a[stk[top_ - 1]] == a[i]) L[i] = L[stk[top_ - 1]];
        else L[i] = stk[top_ - 1];
        stk[top_++] = i;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n) {
        for (int i = 0; i < n; i++) cin >> a[i];
        solve();
        for (int i = 0; i < n; i++) cout << L[i] << " " << R[i] << "\n";
    }
    return 0;
}
