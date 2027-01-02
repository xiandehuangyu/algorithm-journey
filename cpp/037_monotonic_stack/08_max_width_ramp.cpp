// 找两个位置 i < j，满足 a[i] <= a[j]，让 j - i 尽量大。没有就是 0
// 对应原库：class053/Code01_MaximumWidthRamp.java
// 测试链接：https://leetcode.cn/problems/maximum-width-ramp/
//
// 输入：第一行 n；第二行 n 个整数（2 <= n <= 5e4，0 <= 每个数 <= 5e4）
// 输出：最大的 j - i
// 样例输入：
// 6
// 6 0 8 2 1 5
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxWidthRamp(vector<int>& a) {
    int n = a.size(), top_ = 0, ans = 0;
    vector<int> stk(n);
    // 哪些位置有可能当左端点：左边如果有一个小于等于它的，那个位置既更靠左，条件又更容易满足，它就没有用了。
    // 所以只留下"比左边所有数都小"的位置。这里只进不出，栈顶就是目前最小的，和它比就行
    for (int i = 0; i < n; i++)
        if (!top_ || a[stk[top_ - 1]] > a[i]) stk[top_++] = i;
    // 右端点从右往左试。栈顶一旦和 j 配上，就可以弹出：以后的 j 更靠左，配它只会更短
    for (int j = n - 1; j >= 0; j--)
        while (top_ && a[stk[top_ - 1]] <= a[j]) ans = max(ans, j - stk[--top_]);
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
    cout << maxWidthRamp(a) << "\n";
    return 0;
}
