// 只有 1 种数出现了奇数次，其他都出现了偶数次，找出它
// 对应原库：class030/Code04_SingleNumber.java
// 测试链接：https://leetcode.cn/problems/single-number/
//
// 输入：第一行 n，第二行 n 个整数
// 输出：出现奇数次的数
// 样例输入：
// 5
// 4 1 2 1 2
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int singleNumber(vector<int>& a) {
    // 异或和顺序无关，所以可以想象成把相同的数都挪到一起：
    // 偶数个相同的数异或成 0，奇数个相同的数异或后剩下它自己
    int ans = 0;  // 从 0 开始，因为 0 ^ x = x，不影响结果
    for (int x : a) ans ^= x;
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
    cout << singleNumber(a) << "\n";
    return 0;
}
