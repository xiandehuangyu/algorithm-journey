// 把 n 分成 k 份，每份至少是 1，顺序不同算同一种，有几种分法
// 对应原库：class128/Code01_SplitNumber.java
// 测试链接：https://www.luogu.com.cn/problem/P1025
//
// 输入：一行两个数，n k
// 输出：有几种分法
// 样例输入：
// 7 3
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

long long f[205][205];  // f[i][j]：i 个苹果，j 个盘子，盘子可以空着，有几种

int main() {
    int n, k;
    cin >> n >> k;
    if (n < k) {  // 不够每份 1 个
        cout << "0\n";
        return 0;
    }
    n -= k;  // 每份先放 1 个，剩下的随便放，就和放苹果一样了
    for (int j = 0; j <= k; j++) f[0][j] = 1;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= k; j++) {
            f[i][j] = f[i][j - 1];
            if (i >= j) f[i][j] += f[i - j][j];
        }
    cout << f[n][k] << "\n";
    return 0;
}
