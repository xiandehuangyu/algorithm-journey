// 选出一些数，顺序不变，挨着的两个数按位与（&）不能是 0，最多选几个
// 对应原库：class127/Code04_LongestAddNotZero.java
// 测试链接：https://www.luogu.com.cn/problem/P4310
//
// 输入：第一行 n；第二行 n 个数
// 输出：最多选几个
// 样例输入：
// 3
// 1 2 3
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

int f[30];  // f[j]：最后选的那个数，第 j 位是 1，最多选了几个

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, ans = 0;
    cin >> n;
    while (n--) {
        int x, len = 1;  // len：最后选的是 x，最多选几个。前面一个都不选，就是 1
        cin >> x;
        for (int j = 0; j < 30; j++)
            if (x >> j & 1) len = max(len, f[j] + 1);  // 第 j 位都是 1，就能接上
        for (int j = 0; j < 30; j++)
            if (x >> j & 1) f[j] = len;  // len 至少是 f[j] + 1，所以一定更大
        ans = max(ans, len);
    }
    cout << ans << "\n";
    return 0;
}
