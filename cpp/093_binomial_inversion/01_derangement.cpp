// n 封信，n 个信封，每一封都装错，有几种装法？
// 对应原库：class145/Code01_Derangement.java
// 测试链接：https://www.luogu.com.cn/problem/P1595
//
// 输入：n（1 到 20）
// 输出：几种
// 样例输入：
// 3
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// 写法 1：二项式反演。这一章的题都这样做
// 先挑 i 封一定装对，别的随便装：C(n, i) × (n - i)!，约掉以后就是 n! ÷ i!
// 正好 0 封装对 = i 是双数的加，单数的减
ll ways1(int n) {
    ll ans = 0, g = 1;  // g：n! ÷ i!。从 i = n 开始，正好是 1
    for (int i = n; i >= 0; i--) {
        ans += i % 2 == 0 ? g : -g;
        g *= i;  // n! ÷ (i - 1)! = n! ÷ i! × i
    }
    return ans;
}

// 写法 2：递推。只有这一道题能用，更短
ll ways2(int n) {
    ll a = 1, b = 0;  // 0 封信：1 种；1 封信：0 种
    for (int i = 2; i <= n; i++) {
        ll c = (i - 1) * (a + b);
        a = b;
        b = c;
    }
    return b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cout << ways1(n) << "\n";
    return 0;
}
