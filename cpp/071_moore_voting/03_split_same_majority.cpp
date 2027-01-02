// 把数组切成左右两部分，都不能是空的。要让左边超过一半的数，和右边超过一半的数，是同一个。
// 返回最靠左的切法：左边最后一个数的下标，从 0 开始。切不出来就返回 -1
// 对应原库：class116/Code04_SplitSameWaterKing.java
// 测试链接：https://leetcode.cn/problems/minimum-index-of-a-valid-split/
//
// 输入：第一行 n；第二行 n 个数
// 输出：一个下标，或者 -1
// 样例输入：
// 10
// 2 1 3 1 1 1 7 1 2 1
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minimumIndex(vector<int>& a) {
    int n = a.size(), x = 0, hp = 0;
    // 两边都超过一半的数，合起来也一定超过一半。所以只可能是整个数组的那一个
    for (int v : a) {
        if (hp == 0) x = v;
        hp += v == x ? 1 : -1;
    }
    int all = count(a.begin(), a.end(), x), left = 0;  // x 一共有几个，左边有几个
    for (int i = 0; i < n - 1; i++) {
        left += a[i] == x;
        // 左边有 i + 1 个数，右边有 n - 1 - i 个数。写成乘 2，就不用管除不除得尽
        if (left * 2 > i + 1 && (all - left) * 2 > n - 1 - i) return i;
    }
    return -1;
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& v : a) cin >> v;
    cout << minimumIndex(a) << "\n";
    return 0;
}
