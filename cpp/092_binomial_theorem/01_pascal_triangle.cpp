// 打印杨辉三角的前 n 行
// 对应原库：class144/Code01_PascalTriangle.java
// 测试链接：https://www.luogu.com.cn/problem/P5732
//
// 输入：n（1 到 20）
// 输出：n 行，第 1 行 1 个数，第 2 行 2 个数……
// 样例输入：
// 6
// 样例输出：
// 1
// 1 1
// 1 2 1
// 1 3 3 1
// 1 4 6 4 1
// 1 5 10 10 5 1

#include <bits/stdc++.h>
using namespace std;

int n;
int c[25][25];  // c[i][j]：从 i 个里选 j 个，有几种。也是 (a + b) 的 i 次方展开以后，第 j 项前面的数

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) {
        c[i][0] = c[i][i] = 1;  // 一个都不选，或者全选，都只有 1 种
        // 看最后一个：选它，前面 i - 1 个里再选 j - 1 个；不选它，前面 i - 1 个里选 j 个
        for (int j = 1; j < i; j++) c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j <= i; j++) cout << c[i][j] << (j == i ? "\n" : " ");
    return 0;
}
