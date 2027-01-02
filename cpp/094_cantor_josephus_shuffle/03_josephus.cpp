// n 个人围成一圈，从 1 号开始报数，报到 k 的人出去，下一个人再从 1 开始报。最后剩下的是几号？
// 对应原库：class146/Code03_Joseph.java
// 测试链接：https://www.luogu.com.cn/problem/P8671
//
// 输入：n k（最大 10^6）
// 输出：最后剩下几号
// 样例输入：
// 10 3
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    int x = 0;  // 只剩 1 个人的时候，最后剩下的就是第 0 个（从 0 开始数）
    // 倒着推回去。c 个人的时候，第 k - 1 个出去，从第 k 个重新数。所以新的第 x 个，就是原来的第 x + k 个
    for (int c = 2; c <= n; c++) x = (x + k) % c;
    cout << x + 1 << "\n";
    return 0;
}
