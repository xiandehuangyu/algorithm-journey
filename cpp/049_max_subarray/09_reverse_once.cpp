// 可以把数组里连续的一段翻转一次，翻转以后，最大的子数组和是多少
// 对应原库：class071/Code05_ReverseArraySubarrayMaxSum.java
// 测试链接：无
//
// 输入：第一行 n（1 到 100000），第二行 n 个数（-10000 到 10000）
// 输出：最大的和
// 样例输入：
// 6
// 4 -5 3 -2 -1 6
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    // from[i]：必须以 i 开头，往右最大的和
    vector<int> from(n);
    from[n - 1] = a[n - 1];
    for (int i = n - 2; i >= 0; i--) from[i] = max(a[i], a[i] + from[i + 1]);

    // 翻转一次，相当于可以把分开的两段拼在一起。所以求不重叠的两段，和最大是多少。
    // 右边那一段从 i 开始，左边那一段是 0 到 i - 1 里最大的
    int pre = a[0], best = a[0];  // best：0 到 i - 1 里，最大的一段
    int ans = a[0];
    for (int i = 1; i < n; i++) {
        ans = max(ans, best + from[i]);
        pre = max(a[i], pre + a[i]);
        best = max(best, pre);
    }
    cout << max(ans, best) << "\n";  // best：只要一段，全是负数时，拼上另一段反而更小
    return 0;
}
