// 归并分治 2：翻转对数量
// 对应原库：class022/Code02_ReversePairs.java
// 测试链接：https://leetcode.cn/problems/reverse-pairs/
//
// 如果 i < j 且 a[i] > 2 * a[j]，就称 (i, j) 是一个翻转对，求翻转对的数量
//
// 输入：第一行 n，第二行 n 个整数
// 输出：翻转对数量
// 样例输入：
// 5
// 1 3 2 3 1
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> help;

int merge_(vector<int>& a, int l, int m, int r) {
    // 统计：对左边每个 i，看右边有多少个 j 满足 a[i] > 2 * a[j]。
    // 右边有序，满足条件的一定是右边最前面的连续一段 [m+1, j-1]。
    // i 往后走，a[i] 变大，这一段只会变长，所以 j 不用回头
    int ans = 0;
    for (int i = l, j = m + 1; i <= m; i++) {
        // 数值可以到 int 的边界，乘 2 会溢出，必须先转成 long long 再乘
        while (j <= r && (long long)a[i] > 2LL * a[j]) j++;
        ans += j - (m + 1);
    }
    // 为什么统计和归并要分成两段写，不能合在一起？
    // 归并时比较的是 a[i] 和 a[j]，统计时比较的是 a[i] 和 2*a[j]，两者移动的节奏不同。
    // 分开写只是多扫一遍，复杂度还是 O(n)，思路却清楚很多

    int i = l, p1 = l, p2 = m + 1;
    while (p1 <= m && p2 <= r) help[i++] = a[p1] <= a[p2] ? a[p1++] : a[p2++];
    while (p1 <= m) help[i++] = a[p1++];
    while (p2 <= r) help[i++] = a[p2++];
    for (i = l; i <= r; i++) a[i] = help[i];
    return ans;
}

int solve(vector<int>& a, int l, int r) {
    if (l >= r) return 0;
    int m = l + (r - l) / 2;
    int ans = solve(a, l, m);  // 分开写，保证先左、再右、最后合并
    ans += solve(a, m + 1, r);
    ans += merge_(a, l, m, r);
    return ans;
}

int reversePairs(vector<int>& nums) {
    help.resize(nums.size());
    return solve(nums, 0, (int)nums.size() - 1);
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << reversePairs(a) << "\n";
    return 0;
}
