// 只有 1 种数出现次数少于 m 次，其他数都恰好出现 m 次，找出它
// 对应原库：class030/Code06_OneKindNumberLessMtimes.java
// 测试链接：https://leetcode.cn/problems/single-number-ii/ （m = 3 的特例）
//
// 输入：第一行 n m，第二行 n 个整数
// 输出：出现次数少于 m 次的那个数
// 样例输入：
// 7 3
// 0 1 0 1 0 1 99
// 样例输出：
// 99

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int find_(vector<int>& a, int m) {
    // 异或只能抵消"成对"的，m 是 3 就不灵了。换个思路：把每个数拆成 32 位，每一位单独统计。
    // 出现 m 次的数，对每一位的贡献都是 0 或 m，对 m 取余之后都消失了；
    // 剩下的余数，就完全来自我们要找的那个数
    int cnt[32] = {};
    for (int x : a)
        for (int i = 0; i < 32; i++) cnt[i] += (x >> i) & 1;
    unsigned ans = 0;
    for (int i = 0; i < 32; i++) {
        // 它出现了 k 次（1 <= k < m）。如果它这一位是 1，余数就是 k，不是 0；是 0，余数就是 0
        // 1u 不能写成 1：第 31 位是符号位，用 unsigned 移位才规矩
        if (cnt[i] % m != 0) ans |= 1u << i;
    }
    return (int)ans;  // 第 31 位也一起还原了，所以负数同样正确
}

int singleNumber(vector<int>& a) { return find_(a, 3); }
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << find_(a, m) << "\n";
    return 0;
}
