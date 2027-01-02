// 有正有负的数组，和不超过 k 的连续一段，最长有多长（二分的写法）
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
    vector<long long> sum(n + 1), high(n + 1);  // 前缀和、到这里为止最大的前缀和
    for (int i = 1; i <= n; i++) {
        cin >> sum[i];
        sum[i] += sum[i - 1];
        high[i] = max(high[i - 1], sum[i]);
    }
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        // 以 i 结尾，要找最左边的 j，sum[i] - sum[j] <= k，也就是 sum[j] >= sum[i] - k
        // sum 不是从小到大的，不能二分。但是 high 是，而且第一次达到这个数的位置，两个是一样的
        int j = lower_bound(high.begin(), high.begin() + i, sum[i] - k) - high.begin();
        ans = max(ans, i - j);  // 没找到时 j 是 i，长度是 0
    }
    cout << ans << "\n";
    return 0;
}
