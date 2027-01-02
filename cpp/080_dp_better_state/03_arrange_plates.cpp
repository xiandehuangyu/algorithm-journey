// n 个盘子排成一排，每个放 k 种菜里的一种，不能有连续 3 个一样，有几种放法
// 对应原库：class127/Code05_WaysOfArrangePlates.java（原库没有测试链接）
//
// 输入：一行两个数，n k
// 输出：有几种放法，对 1000000007 取余
// 样例输入：
// 3 2
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int main() {
    int n, k;
    cin >> n >> k;
    // same：最后一个和前一个一样，有几种；diff：不一样，有几种
    long long same = 0, diff = k;  // 只有一个盘子，当作不一样
    for (int i = 2; i <= n; i++) {
        long long s = diff;                                 // 一样：前两个不能已经一样了
        long long d = (same + diff) % MOD * (k - 1) % MOD;  // 不一样：前面随便，换一种别的
        same = s, diff = d;
    }
    cout << (same + diff) % MOD << "\n";
    return 0;
}
