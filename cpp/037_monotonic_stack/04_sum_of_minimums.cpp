// 求所有子数组的最小值，加起来是多少，对 1e9 + 7 取余
// 对应原库：class052/Code03_SumOfSubarrayMinimums.java
// 测试链接：https://leetcode.cn/problems/sum-of-subarray-minimums/
//
// 输入：第一行 n；第二行 n 个整数（1 <= n <= 3e4，1 <= 每个数 <= 3e4）
// 输出：所有最小值的和
// 样例输入：
// 4
// 3 1 2 4
// 样例输出：
// 17

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int sumSubarrayMins(vector<int>& arr) {
    const int MOD = 1000000007;
    int n = arr.size(), top_ = 0;
    vector<int> stk(n + 1);
    long long ans = 0;
    // i 多走一步，到 n，假装那里有一个比所有数都小的数，把栈里剩下的全部弹出来，就不用另外写一段收尾的代码
    for (int i = 0; i <= n; i++) {
        // 用 >=，相等时也弹出。这样算出来的范围：左边到"更小的"为止，右边到"更小或者相等的"为止。
        // 两边不一样，才能保证有几个相同的最小值时，这个子数组只算在最右边那一个的头上，不会重复
        while (top_ && (i == n || arr[stk[top_ - 1]] >= arr[i])) {
            int cur = stk[--top_];
            int left = top_ ? stk[top_ - 1] : -1;
            // 左端点有 cur - left 种选法，右端点有 i - cur 种选法，这些子数组的最小值都是 arr[cur]。
            // 三个数相乘最大是 3e4 的三次方，2.7e13，要用 long long
            ans = (ans + (long long)(cur - left) * (i - cur) * arr[cur]) % MOD;
        }
        stk[top_++] = i;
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
    cout << sumSubarrayMins(a) << "\n";
    return 0;
}
