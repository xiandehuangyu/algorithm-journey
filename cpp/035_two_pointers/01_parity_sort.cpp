// 数组里一半是奇数，一半是偶数。重新排列，让偶数下标上放偶数，奇数下标上放奇数。任何一种正确的排列都可以
// 对应原库：class050/Code01_SortArrayByParityII.java
// 测试链接：https://leetcode.cn/problems/sort-array-by-parity-ii/
//
// 输入：第一行 n；第二行 n 个整数（2 <= n <= 2e4，n 是偶数）
// 输出：一行 n 个数
// 样例输入：
// 4
// 4 2 5 7
// 样例输出：
// 2 7 4 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> sortArrayByParityII(vector<int>& nums) {
    int n = nums.size();
    // even：下一个该放偶数的位置；odd：下一个该放奇数的位置。它们前面的都已经放好了。
    // 永远只看最后一个数，它该去哪里就换到哪里，换回来的新数又成了最后一个，继续看
    int even = 0, odd = 1;
    // 有一边放满了，另一边一定也是对的，因为奇数和偶数各占一半
    while (even < n && odd < n) {
        if (nums[n - 1] % 2 == 0) swap(nums[n - 1], nums[even]), even += 2;
        else swap(nums[n - 1], nums[odd]), odd += 2;
    }
    return nums;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    for (int x : sortArrayByParityII(a)) cout << x << " ";
    cout << "\n";
    return 0;
}
