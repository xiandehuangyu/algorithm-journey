// m 个一样的苹果，放进 n 个一样的盘子，盘子可以空着，有几种放法
// 对应原库：class128/Code01_ApplesPlates.java
// 测试链接：https://www.nowcoder.com/practice/bfd8234bb5e84be0b493656e390bdebf
//
// 输入：一行两个数，m n
// 输出：有几种放法
// 样例输入：
// 7 3
// 样例输出：
// 8

#include <bits/stdc++.h>
using namespace std;

long long f[205][205];  // f[i][j]：i 个苹果，j 个盘子，有几种

int main() {
    int m, n;
    cin >> m >> n;
    for (int j = 0; j <= n; j++) f[0][j] = 1;  // 没有苹果，就只有一种：都空着
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) {
            f[i][j] = f[i][j - 1];               // 有盘子空着：拿走一个空盘子
            if (i >= j) f[i][j] += f[i - j][j];  // 没有盘子空着：每个盘子都拿走一个苹果
        }
    cout << f[m][n] << "\n";
    return 0;
}
