// 求正好有 k 种不同数字的子数组，有多少个
// 对应原库：class049/Code06_SubarraysWithKDifferentIntegers.java
// 测试链接：https://leetcode.cn/problems/subarrays-with-k-different-integers/
//
// 输入：第一行 n k；第二行 n 个整数（1 <= n <= 2e4，每个数和 k 都在 1 到 n 之间）
// 输出：个数
// 样例输入：
// 5 2
// 1 2 1 2 3
// 样例输出：
// 7

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 不超过 k 种的子数组有多少个
int atMost(vector<int>& a, int k) {
    vector<int> cnt(a.size() + 1);  // 数字都在 1 到 n 之间，用数组就够了
    int ans = 0, kinds = 0;
    for (int l = 0, r = 0; r < (int)a.size(); r++) {
        if (++cnt[a[r]] == 1) kinds++;
        while (kinds > k)
            if (--cnt[a[l++]] == 0) kinds--;
        // 以 r 结尾的子数组，左边从 l 到 r 都可以，一共 r - l + 1 个。
        // k = 0 时，窗口会变成空的，l = r + 1，加的正好是 0
        ans += r - l + 1;
    }
    return ans;
}

int subarraysWithKDistinct(vector<int>& nums, int k) {
    // 直接求"正好 k 种"，没有单调性：左边往右移，可能一直都是 k 种，也可能突然就少了，不知道该停在哪里。
    // 正好 k 种 = 不超过 k 种 - 不超过 k - 1 种
    return atMost(nums, k) - atMost(nums, k - 1);
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << subarraysWithKDistinct(a, k) << "\n";
    return 0;
}
