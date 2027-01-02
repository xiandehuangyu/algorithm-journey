// 把 n 写成若干个质数相乘，从小到大输出。有重复的，也要重复输出
// 对应原库：class097/Code03_PrimeFactors.java 的 f 方法（原库重复的只打印一次）
// 测试链接：https://www.luogu.com.cn/problem/B3715
//
// 输入：第一行有几组数据（最多 10）；接下来每行一个 n（2 <= n <= 10^12）
// 输出：每组一行，从小到大的质因数
// 样例输入：
// 3
// 4012100
// 8
// 13
// 样例输出：
// 2 2 5 5 53 757
// 2 2 2
// 13

#include <bits/stdc++.h>
using namespace std;

vector<long long> factorize(long long n) {
    vector<long long> ans;
    // n 会被越除越小，i * i <= n 用的是变小以后的 n，所以常常很快就停了
    for (long long i = 2; i * i <= n; i++)
        // 找到一个，就把它除干净。这样能整除的 i 一定是质数，不用检查：
        // 如果 i = a × b，前面试到 a 的时候，已经把 a 除干净了，现在就不可能还能被 i 整除
        while (n % i == 0) {
            ans.push_back(i);
            n /= i;
        }
    // 剩下的如果大于 1，它自己就是一个质数，不能漏
    if (n > 1) ans.push_back(n);
    return ans;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;
        for (long long p : factorize(n)) cout << p << " ";
        cout << "\n";
    }
    return 0;
}
