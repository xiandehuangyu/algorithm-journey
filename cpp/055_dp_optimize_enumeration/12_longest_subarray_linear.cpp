// 有正有负的数组，和不超过 k 的连续一段，最长有多长（O(n) 的写法）
// 对应原库：class083/Code04_LongestSubarraySumNoMoreK.java
// 测试链接：https://www.nowcoder.com/practice/3473e545d6924077a4f7cbc850408ade （整个文件直接提交）
//
// 输入：第一行 n k，第二行 n 个数
// 输出：最长有多长
// 样例输入：
// 5 -2
// 3 -2 -4 0 6
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long k;
    cin >> n >> k;
    vector<long long> a(n), low(n);  // low[i]：从 i 开始的一段，和最小是多少
    vector<int> to(n);               // to[i]：和最小的那一段，后面一个的位置
    for (auto& x : a) cin >> x;
    for (int i = n - 1; i >= 0; i--) {
        low[i] = a[i];
        to[i] = i + 1;
        if (i + 1 < n && low[i + 1] <= 0) {  // 后面那一段不是正的，接上，和不会变大
            low[i] += low[i + 1];
            to[i] = to[i + 1];
        }
    }
    int ans = 0, r = 0;  // 窗口是 l 到 r - 1
    long long sum = 0;
    for (int l = 0; l < n; l++) {
        // 一次接一整段。最省的一段都接不上，再往右就没有办法了
        while (r < n && sum + low[r] <= k) {
            sum += low[r];
            r = to[r];
        }
        ans = max(ans, r - l);
        // l 往右一格，r 不用退回来：比现在还短的，没有必要看了
        if (r > l) sum -= a[l];
        else r = l + 1;  // 窗口是空的，从下一个重新开始
    }
    cout << ans << "\n";
    return 0;
}
