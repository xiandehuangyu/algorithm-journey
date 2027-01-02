// n + 1 个数，都在 1 到 n 之间，只有一个数是重复的（可能重复很多次），找出它。不能修改数组，只能用 O(1) 的额外空间
// 对应原库：class050/Code02_FindTheDuplicateNumber.java
// 测试链接：https://leetcode.cn/problems/find-the-duplicate-number/
//
// 输入：第一行 n；第二行 n + 1 个整数（1 <= n <= 1e5）
// 输出：重复的数
// 样例输入：
// 4
// 1 3 4 2 2
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int findDuplicate(vector<int>& nums) {
    // 把下标看成节点，从 i 走到 nums[i]，数组就变成了一个链表。
    // 重复的数 x，出现在两个下标上，说明有两个节点都指向 x，x 就是环的入口。
    // 接下来和第 21 章"环形链表 II"一模一样
    int slow = nums[0], fast = nums[nums[0]];  // 从 0 出发，慢的走一步，快的走两步
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[nums[fast]];
    }
    // 快指针回到起点，两个都每次走一步，再次相遇的地方就是入口。
    // 起点 0 一定不在环上，因为数字最小是 1，没有任何节点指向 0
    fast = 0;
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[fast];
    }
    return slow;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int& x : a) cin >> x;
    cout << findDuplicate(a) << "\n";
    return 0;
}
