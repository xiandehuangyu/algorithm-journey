// 找到缺失的数字：0~n 一共 n+1 个数，给出其中 n 个，找缺的那个
// 对应原库：class030/Code03_MissingNumber.java
// 测试链接：https://leetcode.cn/problems/missing-number/
//
// 输入：第一行 n，第二行 n 个整数
// 输出：缺的数字
// 样例输入：
// 3
// 3 0 1
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int missingNumber(vector<int>& a) {
    // 把"完整的 0~n"和"实际有的数"全部异或在一起：
    // 出现在两边的数都成对抵消了（x ^ x = 0），只剩下缺的那个。
    // 用求和相减也能做，但求和可能溢出，异或永远不会溢出
    int n = a.size(), ans = n;  // 循环里的 i 只到 n-1，所以先把 n 放进去
    for (int i = 0; i < n; i++) ans ^= i ^ a[i];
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
    cout << missingNumber(a) << "\n";
    return 0;
}
