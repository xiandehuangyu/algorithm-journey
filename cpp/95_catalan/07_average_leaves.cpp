// n 个点的二叉树，每一种样子出现的机会都一样。平均有几个叶子？
// 对应原库：class147/Code09_LeafExpectation.java
// 测试链接：https://www.luogu.com.cn/problem/P3978
//
// 输入：n（最大 10^9）
// 输出：平均有几个叶子，误差要小于 10^-9
// 样例输入：
// 3
// 样例输出：
// 1.200000000

#include <bits/stdc++.h>
using namespace std;

int main() {
    // 所有的树，叶子加起来是 n × f[n-1] 个，一共有 f[n] 种树。
    // f[n] = f[n-1] × (4n - 2) ÷ (n + 1)，除一下，f 都消掉了
    long double n;  // 答案最大有 9 位整数，小数还要 9 位，double 放不下这么多位
    cin >> n;
    cout << fixed << setprecision(9) << n * (n + 1) / (4 * n - 2) << "\n";
    return 0;
}
