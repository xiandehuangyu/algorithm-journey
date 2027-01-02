// 有 2 种数出现了奇数次，其他都出现了偶数次，找出这两种
// 对应原库：class030/Code05_DoubleNumber1.java、class030/Code05_DoubleNumber2.java
// 测试链接：https://leetcode.cn/problems/single-number-iii/
//
// 输入：第一行 n，第二行 n 个整数
// 输出：这两个数（顺序不限，这里从小到大输出）
// 样例输入：
// 6
// 1 2 1 3 2 5
// 样例输出：
// 3 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> singleNumber(vector<int>& a) {
    // 设这两个数是 x 和 y。全部异或之后得到 x ^ y，两个数混在了一起，要想办法拆开
    unsigned all = 0;
    for (int v : a) all ^= v;
    // x 和 y 不相等，所以 x ^ y 至少有一位是 1，说明在这一位上，x 和 y 一个是 0 一个是 1。
    // 取最右边的 1（Brian Kernighan 算法）：
    // 例 all = 01101000，取反加一得 -all = 10011000，两者相与 = 00001000
    //
    // 为什么用 unsigned？all 可能正好是 int 最小值，对它取负是有符号溢出，力扣会直接报错
    unsigned low = all & -all;
    // 用这一位把所有数分成两组：x 和 y 一定被分到不同的组，
    // 其他相同的数一定在同一组（它们每一位都一样），在组内成对抵消。
    // 于是每组都变成了上一题"只有 1 种数出现奇数次"
    unsigned x = 0;
    for (int v : a)
        if ((v & low) == 0) x ^= v;
    return {(int)x, (int)(all ^ x)};  // all = x ^ y，再异或 x，剩下的就是 y
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<int> ans = singleNumber(a);
    sort(ans.begin(), ans.end());
    cout << ans[0] << " " << ans[1] << "\n";
    return 0;
}
