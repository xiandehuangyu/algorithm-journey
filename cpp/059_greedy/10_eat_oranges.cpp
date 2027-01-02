// n 个橘子，每天选一种吃法：吃 1 个；是 2 的倍数，可以吃一半；是 3 的倍数，可以吃三分之二。最少几天吃完
// 对应原库：class089/Code03_MinimumNumberEatOranges.java
// 测试链接：https://leetcode.cn/problems/minimum-number-of-days-to-eat-n-oranges/
//
// 输入：n
// 输出：最少几天
// 样例输入：
// 10
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
unordered_map<int, int> memo;  // n 最大 20 亿，但是真正会遇到的数很少，用哈希表存

int minDays(int n) {
    if (n <= 1) return n;
    if (memo.count(n)) return memo[n];
    // 一个一个吃，只是为了凑成 2 或者 3 的倍数，凑成了就马上吃掉一大半
    int half = n % 2 + 1 + minDays(n / 2);   // 吃 n % 2 天，凑成偶数，再用 1 天吃一半
    int third = n % 3 + 1 + minDays(n / 3);  // 吃 n % 3 天，凑成 3 的倍数，再用 1 天吃到只剩三分之一
    memo[n] = min(half, third);
    return memo[n];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cout << minDays(n) << "\n";
    return 0;
}
