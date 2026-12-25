// 一排 n 盏灯，都是灭的，有 m 个开关。按一个开关，它管的那几盏灯全都变一下。一共能变出几种样子？
// 对应原库：class136/Code04_Lanterns.java
// 测试链接：https://www.luogu.com.cn/problem/P3857
//
// 输入：第一行 n m（都不超过 50）；接着 m 行，每行 n 个字母，第 j 个是 O，就是管第 j 盏，是 X 就不管
// 输出：几种（全灭也算一种），除以 2008 的余数
// 样例输入：
// 2 3
// OO
// XO
// OX
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll b[50];  // b[i]：留下来的数里，最高的 1 在第 i 位的那一个。0 是还没有

// 留下了，返回 true
bool add(ll x) {
    for (int i = 49; i >= 0; i--) {
        if (!(x >> i & 1)) continue;
        if (!b[i]) {
            b[i] = x;
            return true;
        }
        x ^= b[i];
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    int cnt = 0;  // 留下了几个
    while (m--) {
        string s;
        cin >> s;
        ll x = 0;  // 一个开关就是一个二进制数，管第 j 盏，第 j 位就是 1
        for (int j = 0; j < n; j++)
            if (s[j] == 'O') x |= 1LL << j;
        cnt += add(x);
    }
    // 留下来的每个数，选和不选，变出来的样子都不一样
    cout << (1LL << cnt) % 2008 << "\n";
    return 0;
}
