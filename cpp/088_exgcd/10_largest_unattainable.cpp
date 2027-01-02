// 两种硬币，面值 a 和 b，没有公约数（除了 1），每种都有无数个。凑不出来的钱数里，最大的是多少
// 对应原库：class140/Code05_LargestUnattainable.java
// 测试链接：https://www.luogu.com.cn/problem/P3951
//
// 输入：一行两个整数 a b（最大 10^9）
// 输出：凑不出来的最大的钱数。保证有凑不出来的
// 样例输入：
// 3 7
// 样例输出：
// 11

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ll a, b;
    cin >> a >> b;
    // 每个钱数，都可以写成 a * x + b * y，让 x 在 0 到 b - 1 里面。这时 y 是负数，就是凑不出来
    // 要最大，x 就是 b - 1，y 就是 -1
    cout << a * (b - 1) - b << "\n";
    return 0;
}
