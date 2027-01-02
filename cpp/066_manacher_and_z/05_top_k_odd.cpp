// 把所有长度是奇数的回文子串，按长度从大到小排好，前 k 个的长度乘起来，对 19930726 取余。
// 不够 k 个就输出 -1
// 对应原库：class104/Code04_TopKOddLengthProduct.java
// 测试链接：https://www.luogu.com.cn/problem/P1659
//
// 输入：第一行 n 和 k（n 最大 10^6，k 最大 10^12）；第二行长度是 n 的字符串
// 输出：乘积取余的结果，或者 -1
// 样例输入：
// 5 4
// ababa
// 样例输出：
// 135

#include <bits/stdc++.h>
using namespace std;

const int MOD = 19930726;

vector<int> manacher(const string& s) {  // 讲解在 01_manacher.cpp
    string t = "#";
    for (char c : s) {
        t += c;
        t += '#';
    }
    int n = t.size();
    vector<int> p(n);
    for (int i = 0, c = 0, r = 0; i < n; i++) {
        int len = i < r ? min(p[2 * c - i], r - i) : 1;
        while (i - len >= 0 && i + len < n && t[i - len] == t[i + len]) len++;
        if (i + len > r) {
            r = i + len;
            c = i;
        }
        p[i] = len;
    }
    return p;
}

long long power(long long x, long long n) {  // 快速幂，第 62 章
    long long ans = 1;
    for (; n > 0; n /= 2) {
        if (n % 2 == 1) ans = ans * x % MOD;
        x = x * x % MOD;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long k;
    string s;
    cin >> n >> k >> s;
    vector<int> p = manacher(s);
    vector<int> cnt(n + 1);  // cnt[len]：有几个中心，最长的回文正好是 len
    // 只看中心是字母的（下标是奇数），它们的回文长度才是奇数
    for (int i = 1; i < (int)p.size(); i += 2) cnt[p[i] - 1]++;
    long long ans = 1;
    long long sum = 0;  // 长度是 len 的回文有几个。中心的最长不小于 len，就会有一个，所以是一路加起来
    for (int len = n % 2 == 1 ? n : n - 1; len >= 1 && k > 0; len -= 2) {
        sum += cnt[len];
        long long use = min(k, sum);
        // 最多要乘几千亿次，不能一个一个乘
        ans = ans * power(len, use) % MOD;
        k -= use;
    }
    cout << (k > 0 ? -1 : ans) << "\n";
    return 0;
}
