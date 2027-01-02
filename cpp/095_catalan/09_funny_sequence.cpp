// 把 1 到 2n 排成一排。第 1、3、5……个越来越大，第 2、4、6……个越来越大，第 1 个比第 2 个小，第 3 个比第 4 个小……
// 有多少种？打印除以 p 的余数，p 不一定是质数
// 对应原库：class147/Code05_FunnySequence.java
// 测试链接：https://www.luogu.com.cn/problem/P3200
//
// 输入：n p（n 最大 10^6，p 最大 10^9）
// 输出：有多少种，除以 p 的余数
// 样例输入：
// 3 10
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 2000005;

int n;
ll MOD;
int low[N];  // low[i]：i 最小的质因数
int cnt[N];  // cnt[i]：要乘几个 i。在分母里的，就是负的
vector<int> primes;

ll power(ll x, ll p) {
    ll ans = 1;
    for (; p > 0; p >>= 1) {
        if (p & 1) ans = ans * x % MOD;
        x = x * x % MOD;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> MOD;
    // 欧拉筛，顺手记下每个数最小的质因数
    for (int i = 2; i <= 2 * n; i++) {
        if (low[i] == 0) low[i] = i, primes.push_back(i);
        for (int q : primes) {
            if ((ll)i * q > 2 * n) break;
            low[i * q] = q;
            if (i % q == 0) break;
        }
    }
    // 从 1 到 2n 一个一个放，放到单数位是进栈，双数位是出栈，所以是第 n 个卡特兰数：(2n)! ÷ (n + 1)! ÷ n!
    // (2n)! ÷ (n + 1)! 消掉以后，分子是 n + 2 到 2n，分母是 2 到 n
    for (int i = n + 2; i <= 2 * n; i++) cnt[i]++;
    for (int i = 2; i <= n; i++) cnt[i]--;
    // 从大到小，把每个数拆成"最小的质因数"和"剩下的"。剩下的比它小，后面还会再拆
    for (int i = 2 * n; i >= 2; i--)
        if (low[i] < i) {
            cnt[low[i]] += cnt[i];
            cnt[i / low[i]] += cnt[i];
        }
    // 只剩下质数了。答案是整数，所以质数的个数都不会是负的，只要乘，不用除
    ll ans = 1;
    for (int q : primes) ans = ans * power(q, cnt[q]) % MOD;
    cout << ans << "\n";
    return 0;
}
