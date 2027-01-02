// 给 n 个数，去掉不是质数的，按原来的顺序输出剩下的
// 对应原库：class097/Code01_SmallNumberIsPrime.java
// 测试链接：https://www.luogu.com.cn/problem/P5736（原库没有给，这道题正好能用）
//
// 输入：第一行 n；第二行 n 个正整数（题目里最大 10^5。这个写法，10^12 也很快）
// 输出：剩下的质数，用空格隔开
// 样例输入：
// 6
// 1 2 9 13 91 97
// 样例输出：
// 2 13 97

#include <bits/stdc++.h>
using namespace std;

bool isPrime(long long n) {
    if (n <= 1) return false;  // 1 不是质数，要单独说，下面的循环管不到它
    // 如果 n = a × b，a 和 b 不可能都比根号 n 大。所以试到根号 n 还没有，就一定没有了。
    // 写成 i * i <= n，不用 sqrt，就不用担心小数的误差。
    // i 要用 long long：n 接近 21 亿的时候，i * i 会超过 int
    for (long long i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    while (n--) {
        long long x;
        cin >> x;
        if (isPrime(x)) cout << x << " ";
    }
    cout << "\n";
    return 0;
}
