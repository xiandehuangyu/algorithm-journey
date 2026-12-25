// n 只虫子，奇数条腿的是外星虫子，偶数条腿的是地球虫子。每次放几只进机器，告诉你腿的总数是奇数还是偶数
// 一共 m 次。最少看前几次，就能把每一只都分清楚？
// 对应原库：class134/Code03_AlienInsectLegs.java
// 测试链接：https://www.luogu.com.cn/problem/P2447
//
// 输入：第一行 n m；接着 m 行，每行一个长 n 的 01 串，1 是放进去了，再空一格，1 是奇数，0 是偶数
// 输出：分不清打印 Cannot Determine；不然先打印看前几次，再打印 n 行，外星的 ?y7M#，地球的 Earth
// 样例输入：
// 3 5
// 011 1
// 110 1
// 101 0
// 111 1
// 010 1
// 样例输出：
// 4
// Earth
// ?y7M#
// Earth

#include <bits/stdc++.h>
using namespace std;

int n, m;
bitset<1005> a[2005];  // a[i][j]：第 i 次有没有放第 j 只。第 n + 1 位：腿的总数是不是奇数

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        string s;
        int x;
        cin >> s >> x;
        for (int j = 1; j <= n; j++) a[i][j] = s[j - 1] == '1';
        a[i][n + 1] = x;
    }
    int k = 0;  // 最下面用到了第几次
    for (int c = 1; c <= n; c++) {
        // 从上往下，找第一个。不能随便挑：挑了下面的，k 就变大了
        int p = c;
        while (p <= m && !a[p][c]) p++;
        if (p > m) {
            cout << "Cannot Determine\n";
            return 0;
        }
        k = max(k, p);
        swap(a[p], a[c]);
        for (int i = 1; i <= m; i++)
            if (i != c && a[i][c]) a[i] ^= a[c];  // 一整行一起异或，一次算 64 位
    }
    cout << k << "\n";
    for (int i = 1; i <= n; i++) cout << (a[i][n + 1] ? "?y7M#" : "Earth") << "\n";
    return 0;
}
