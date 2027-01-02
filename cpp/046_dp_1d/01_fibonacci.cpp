// 斐波那契数：F(0) = 0，F(1) = 1，后面每一项是前面两项的和。求 F(n)
// 对应原库：class066/Code01_FibonacciNumber.java
// 测试链接：https://leetcode.cn/problems/fibonacci-number/
//
// 输入：一个整数 n（0 <= n <= 30）
// 输出：第一行是四种写法的答案（应该都一样），第二行是写法 1 和写法 2 各调用了多少次函数
// 样例输入：
// 6
// 样例输出：
// 8 8 8 8
// 25 11

#include <bits/stdc++.h>
using namespace std;

int cnt1, cnt2;  // 数一数函数调用了多少次，只是为了对比，和答案没有关系

// 写法 1：直接递归。f(4) 会用到 f(2)，f(3) 也会用到 f(2)，同一个数算了很多遍
int fib1(int i) {
    cnt1++;
    if (i <= 1) return i;
    return fib1(i - 1) + fib1(i - 2);
}

// 写法 2：记忆化搜索。和写法 1 只差两处：算之前先查，算完了记下来
int memo[35];
int fib2(int i) {
    cnt2++;
    if (i <= 1) return i;
    if (memo[i] != -1) return memo[i];
    return memo[i] = fib2(i - 1) + fib2(i - 2);
}

// 写法 3：递推。f(i) 只用到比 i 小的，所以从小到大填，填到 i 的时候，要用的都已经有了
int fib3(int n) {
    vector<int> dp(n + 2);  // 多开一个，n = 0 时，dp[1] 也不会越界
    dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

// 写法 4：只留两个数。每次只用到前两项，更早的不会再用，不用存下来
// ===== 提交区开始 =====
int fib(int n) {
    int a = 0, b = 1;  // a 是 F(i)，b 是 F(i + 1)，一开始 i = 0
    for (int i = 0; i < n; i++) {
        int c = a + b;
        a = b, b = c;
    }
    return a;
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    memset(memo, -1, sizeof memo);  // -1 表示还没有算过。不能用 0，因为 0 可能就是答案
    cout << fib1(n) << " " << fib2(n) << " " << fib3(n) << " " << fib(n) << "\n";
    cout << cnt1 << " " << cnt2 << "\n";
    return 0;
}
