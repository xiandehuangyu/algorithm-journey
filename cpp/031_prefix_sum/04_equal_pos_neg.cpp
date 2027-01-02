// 求正数和负数个数相等的最长子数组的长度，没有就是 0（数组里可以有 0，0 既不是正数也不是负数）
// 对应原库：class046/Code04_PositivesEqualsNegtivesLongestSubarray.java
// 测试链接：https://www.nowcoder.com/practice/545544c060804eceaed0bb84fcd992fb
//
// 输入：第一行 n；第二行 n 个整数（1 <= n <= 1e5）
// 输出：最长的长度
// 样例输入：
// 5
// 1 -2 1 1 1
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, a[N];
// 前缀和只可能在 -n 到 n 之间，范围很小，用数组代替哈希表。
// 下标不能是负数，所以每个前缀和都加上 n 再当作下标
int first_[2 * N];

int solve() {
    fill(first_, first_ + 2 * n + 1, -1);  // -1 表示没有出现过。只清空用得到的部分，数据有很多组时才不会超时
    first_[0 + n] = 0;
    int ans = 0, sum = 0;
    for (int i = 1; i <= n; i++) {
        // 正数看成 1，负数看成 -1，0 还是 0。正负个数相等，就是和为 0
        sum += (a[i] > 0) - (a[i] < 0);
        // 和为 0，就是两个前缀和相等，所以直接找和自己一样的
        int& f = first_[sum + n];
        if (f == -1) f = i;
        else ans = max(ans, i - f);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n) {
        for (int i = 1; i <= n; i++) cin >> a[i];
        cout << solve() << "\n";
    }
    return 0;
}
