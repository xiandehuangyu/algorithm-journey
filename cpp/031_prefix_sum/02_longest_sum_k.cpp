// 数组里有正数、负数和 0，求和正好是 k 的最长子数组的长度，没有就是 0
// 对应原库：class046/Code02_LongestSubarraySumEqualsAim.java
// 测试链接：https://www.nowcoder.com/practice/36fb0fd3c656480c92b569258a1223d5
//
// 输入：第一行 n k；第二行 n 个整数（1 <= n <= 1e5，-1e9 <= k <= 1e9，每个数在 -100 到 100 之间）
// 输出：最长的长度
// 样例输入：
// 5 0
// 1 -2 1 1 1
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, k, a[N];

int solve() {
    unordered_map<int, int> first;  // 每个前缀和，最早是在加完第几个数时出现的
    // 一个数都没加的时候，前缀和就已经是 0 了。
    // 漏掉这句，所有从第一个数开始的子数组都找不到
    first[0] = 0;
    int ans = 0, sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += a[i];
        // 要求 sum - 前面的某个前缀和 = k，所以去找 sum - k
        auto it = first.find(sum - k);
        if (it != first.end()) ans = max(ans, i - it->second);
        // emplace：已经有了就什么都不做。只留最早的，因为子数组的右边固定在 i，左边越靠左越长
        first.emplace(sum, i);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n >> k) {
        for (int i = 1; i <= n; i++) cin >> a[i];
        cout << solve() << "\n";
    }
    return 0;
}
