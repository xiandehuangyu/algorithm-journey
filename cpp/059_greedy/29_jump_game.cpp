// 从下标 0 开始往右跳，在下标 i 最多能跳 nums[i] 格，跳到最后一格最少要跳几次（保证能到）
// 对应原库：class093/Code01_JumpGameII.java
// 测试链接：https://leetcode.cn/problems/jump-game-ii/
//
// 输入：第一行 n，第二行 n 个数
// 输出：最少跳几次
// 样例输入：
// 8
// 2 1 3 1 1 2 1 4
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int jump(vector<int>& nums) {
    int ans = 0;
    int cur = 0;   // 跳 ans 次以内，最远能到哪
    int next = 0;  // 再多跳一次，最远能到哪
    for (int i = 0; i < (int)nums.size(); i++) {
        if (i > cur) {  // 跳 ans 次到不了 i，一定要再跳一次
            ans++;
            cur = next;
        }
        next = max(next, i + nums[i]);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << jump(a) << "\n";
    return 0;
}
