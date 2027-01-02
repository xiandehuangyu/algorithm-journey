// 给 n 个整数，每个都乘上一个整数（可以是负数，也可以是 0），再加起来。结果要大于 0，最小是多少
// 对应原库：class139/Code01_BezoutLemma.java
// 测试链接：https://www.luogu.com.cn/problem/P4549
//
// 输入：第一行 n（最大 20）；第二行 n 个整数，绝对值不超过 100000，不全是 0
// 输出：最小的正数
// 样例输入：
// 2
// 4059 -1782
// 样例输出：
// 99

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, g = 0;  // 0 和 a 的最大公约数是 a，所以从 0 开始
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        g = gcd(g, abs(a));  // 可以加几个，也可以减几个，所以 a 是正是负都一样
    }
    cout << g << "\n";
    return 0;
}
