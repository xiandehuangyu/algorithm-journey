// 小于 n 的质数，一共有几个
// 对应原库：class097/Code04_EhrlichAndEuler.java
// 测试链接：https://leetcode.cn/problems/count-primes/
//
// 输入：一个整数 n（0 <= n <= 5000000）
// 输出：小于 n 的质数有几个
// 样例输入：
// 10
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 写法 1：埃氏筛。每找到一个质数，就把它的倍数全部划掉
int countPrimes(int n) {
    vector<char> bad(max(n, 2));  // bad[x]：x 被划掉了，不是质数
    for (int i = 2; i < n; i++) {
        if (bad[i]) continue;
        // 从 i * i 开始划：i * 2、i * 3 这些，划 2 和 3 的倍数时，已经划过了。
        // i * i 会超过 int，所以用 long long
        for (long long j = (long long)i * i; j < n; j += i) bad[j] = 1;
    }
    int ans = 0;
    for (int i = 2; i < n; i++) ans += !bad[i];
    return ans;
}

// 写法 2：欧拉筛，提交时改名为 countPrimes。每个合数，只被它最小的质因数划一次
int countPrimes2(int n) {
    vector<char> bad(max(n, 2));
    vector<int> primes;  // 从小到大，已经找到的质数
    for (int i = 2; i < n; i++) {
        if (!bad[i]) primes.push_back(i);
        for (int p : primes) {
            if (i * p >= n) break;
            bad[i * p] = 1;
            // p 是 i 最小的质因数，到这里就停。后面更大的质数 q，i * q 最小的质因数还是 p，不是 q，轮不到 q 来划
            if (i % p == 0) break;
        }
    }
    return primes.size();
}

// 写法 3：只要个数的话，偶数根本不用看。提交时改名为 countPrimes
int countPrimes3(int n) {
    if (n <= 2) return 0;
    vector<char> bad(n);
    int ans = n / 2;  // 先当作 2 和所有的奇数（1 除外）都是质数，发现一个不是的，就减 1
    for (int i = 3; (long long)i * i < n; i += 2) {
        if (bad[i]) continue;
        for (int j = i * i; j < n; j += 2 * i)  // 每次加 2i，跳过偶数
            if (!bad[j]) bad[j] = 1, ans--;
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    int ans = countPrimes(n);
    assert(ans == countPrimes2(n) && ans == countPrimes3(n));
    cout << ans << "\n";
    return 0;
}
