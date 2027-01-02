// 给 n 个字符串，一共有几个不同的？
// 对应原库：class105/Code01_DifferentStrings.java
// 测试链接：https://www.luogu.com.cn/problem/P3370
//
// 输入：第一行 n（最大 10000）；下面 n 行，每行一个字符串，只有数字和大小写字母，最长 1500
// 输出：不同的有几个
// 样例输入：
// 5
// abc
// ab
// abc
// Ab
// b1
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
const ull B = 499;  // 进制。要比所有字符的编号都大，ASCII 码最大是 122
ull a[10005];

// 把字符串看成一个 B 进制的数。数字太大放不下，超出的部分就让它丢掉，
// 用 unsigned long long 的话，正好就是对 2^64 取余
ull value(const string& s) {
    ull h = 0;
    // 直接用 ASCII 码，都大于 0。不能让哪个字符是 0，不然前面多几个它，结果还是一样
    for (char c : s) h = h * B + c;
    return h;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        a[i] = value(s);  // 字符串以后都不用了，只留下一个数
    }
    sort(a, a + n);
    cout << unique(a, a + n) - a << "\n";
    return 0;
}
