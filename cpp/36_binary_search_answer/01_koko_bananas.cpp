// 有 n 堆香蕉，每小时选一堆，吃掉其中 k 根（不够 k 根就吃完这一堆，这个小时不再吃别的）。
// 要在 h 小时之内全部吃完，速度 k 最小是多少
// 对应原库：class051/Code01_KokoEatingBananas.java
// 测试链接：https://leetcode.cn/problems/koko-eating-bananas/
//
// 输入：第一行 n h；第二行 n 个整数，每堆的根数（1 <= n <= 1e4，n <= h <= 1e9，1 <= 根数 <= 1e9）
// 输出：最小的速度
// 样例输入：
// 4 8
// 3 6 7 11
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minEatingSpeed(vector<int>& piles, int h) {
    // 答案的范围：最慢是 1。最快只需要到最大的那一堆，再快也没用，因为一小时只能吃一堆
    int l = 1, r = *max_element(piles.begin(), piles.end()), ans = r;
    while (l <= r) {
        int m = l + (r - l) / 2;
        // 速度定成 m，要几个小时？速度是 1 时，最多要 1e4 * 1e9 = 1e13 小时，必须用 long long
        long long hours = 0;
        for (int x : piles) hours += (x + m - 1) / m;  // x / m 向上取整。x + m - 1 小于 2e9，int 放得下
        if (hours <= h) ans = m, r = m - 1;  // 来得及，记下来，再试试更慢的
        else l = m + 1;                      // 来不及，只能更快
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, h;
    cin >> n >> h;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << minEatingSpeed(a, h) << "\n";
    return 0;
}
