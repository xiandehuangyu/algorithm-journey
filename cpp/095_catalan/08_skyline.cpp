// 1 到 n 的排列里，不能从左到右挑出三个数，一个比一个大。这样的排列有多少种？打印除以 10^6 的余数
// 对应原库：class147/Code07_Skyline.java
// 测试链接：https://www.luogu.com.cn/problem/SP7897
//
// 输入：有很多行，每行一个 n（最大 1000），最后一行是 0
// 输出：每个 n 打印一行
// 样例输入：
// 3
// 4
// 0
// 样例输出：
// 5
// 14

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000;
const int N = 1000;
long long f[N + 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 从左到右，记住最小的数是几。它变小 1，就是进栈；放好一个位置，就是出栈。所以还是卡特兰数
    f[0] = 1;
    for (int i = 1; i <= N; i++)
        for (int j = 0; j < i; j++) f[i] = (f[i] + f[j] * f[i - 1 - j]) % MOD;  // 10^6 不是质数，只用加和乘
    int n;
    while (cin >> n && n > 0) cout << f[n] << "\n";
    return 0;
}
