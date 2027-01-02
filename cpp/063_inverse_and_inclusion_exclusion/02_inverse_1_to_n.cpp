// 求 1 到 n 每个数的逆元，对 p 取余，p 是质数
// 对应原库：class099/Code02_InverseSerial.java
// 测试链接：https://www.luogu.com.cn/problem/P3811
//
// 输入：n p（1 <= n <= 3 × 10^6，n < p < 20000528）
// 输出：n 行，第 i 行是 i 的逆元
// 样例输入：
// 10 13
// 样例输出：
// 1
// 7
// 9
// 10
// 8
// 11
// 2
// 5
// 3
// 4

#include <bits/stdc++.h>
using namespace std;

int inv[3000001];

int main() {
    ios::sync_with_stdio(false);  // 要输出 300 万行，时限只有 0.5 秒，这两行一定要写
    cin.tie(nullptr);
    int n, p;
    cin >> n >> p;
    inv[1] = 1;
    // p = (p / i) × i + p % i，从这个式子推出来的，见 README。
    // p % i 比 i 小，所以它的逆元前面已经算好了。
    // 前面写 p -，是因为推出来的是负数，要变成正的
    for (int i = 2; i <= n; i++) inv[i] = p - (long long)(p / i) * inv[p % i] % p;
    for (int i = 1; i <= n; i++) cout << inv[i] << '\n';  // 用 '\n'，不要用 endl
    return 0;
}
