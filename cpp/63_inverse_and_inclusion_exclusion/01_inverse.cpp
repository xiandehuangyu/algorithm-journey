// 求 a ÷ b 对 19260817 取余的结果。a 和 b 有一万多位
// 对应原库：class099/Code01_InverseSingle.java（原库没有给题，这道题正好能用）
// 测试链接：https://www.luogu.com.cn/problem/P2613
//
// 输入：第一行 a，第二行 b（0 <= a <= 10^10001，1 <= b <= 10^10001）
// 输出：结果。如果没有，就输出 Angry!
// 样例输入：
// 233
// 666
// 样例输出：
// 18595654

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 19260817;  // 它是质数，所以才能用下面的办法求逆元

ll power(ll a, ll b) {
    ll ans = 1;
    for (; b > 0; b >>= 1) {
        if (b & 1) ans = ans * a % MOD;
        a = a * a % MOD;
    }
    return ans;
}

// 数太长，存不下。一位一位地读，边读边取余（第 27 章讲过）
ll read() {
    string s;
    cin >> s;
    ll x = 0;
    for (char c : s) x = (x * 10 + c - '0') % MOD;
    return x;
}

int main() {
    ll a = read(), b = read();
    // b 是 MOD 的倍数，取余以后是 0。0 乘什么都是 0，不可能变成 1，所以没有逆元
    if (b == 0) cout << "Angry!\n";
    // 除以 b，就是乘上 b 的逆元，也就是 b 的 MOD - 2 次方
    else cout << a * power(b, MOD - 2) % MOD << "\n";
    return 0;
}
