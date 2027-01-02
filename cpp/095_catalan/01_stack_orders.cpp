// 1、2、……、n 按顺序进栈，什么时候出来都可以。出来的顺序，一共有多少种？
// 对应原库：class147/Code01_Catalan.java
// 测试链接：https://www.luogu.com.cn/problem/P1044
//
// 输入：n（最大 18）
// 输出：有多少种
// 样例输入：
// 3
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
int n;
ll f[20];  // f[i]：i 个数，有几种出来的顺序

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    f[0] = 1;  // 一个数都没有，也算 1 种
    for (int i = 1; i <= n; i++)
        // 看第一个进去的，在它前面出来了 j 个，在它后面出来的就是 i - 1 - j 个。两边互相不影响，乘起来
        for (int j = 0; j < i; j++) f[i] += f[j] * f[i - 1 - j];
    cout << f[n] << "\n";
    return 0;
}
