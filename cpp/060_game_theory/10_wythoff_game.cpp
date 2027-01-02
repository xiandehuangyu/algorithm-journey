// 两堆石子，两个人轮流拿。每次可以从一堆里拿任意多颗，也可以从两堆里拿走一样多颗。拿到最后一颗的人赢。先手能不能赢
// 对应原库：class095/Code06_WythoffGame.java
// 测试链接：https://www.luogu.com.cn/problem/P2252 （整个文件直接提交）
//
// 输入：一行，两堆各有几颗
// 输出：先手赢输出 1，后手赢输出 0
// 样例输入：
// 8 4
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b;
    cin >> a >> b;
    if (a > b) swap(a, b);
    // 后手能赢的两堆：小的 = 差 × 黄金分割（1.618……），去掉小数
    // 石子最多有 10 亿颗，用 double 不够准，会错，要用 long double。1.618 也不能自己写几位，要用 sqrtl 算
    long double g = (1 + sqrtl(5.0L)) / 2;
    long long lose = (long long)((b - a) * g);
    cout << (a != lose) << "\n";
    return 0;
}
