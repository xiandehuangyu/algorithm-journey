// 一圈有 M 个灯，每个灯是 0 或者 1。从每个灯开始，顺着读 n 个，能读出 M 个 01 串，这 M 个串要都不一样。
// M 最大是几？M 最大的时候，从哪里断开、怎么摆，读出来的最小？
// 对应原库：class188/Code08_Taiko1.java、class188/Code08_Taiko2.java
// 测试链接：https://www.luogu.com.cn/problem/P10950
//
// 输入：n（最大 11）
// 输出：一行，M 和这一圈
// 样例输入：
// 3
// 样例输出：
// 8 00010111

#include <bits/stdc++.h>
using namespace std;

int n, m;
int cur[1 << 10];
string path;

void walk(int u) {  // 和 06 一样，k 是 2
    while (cur[u] < 2) {
        int d = cur[u]++;
        walk((u * 2 + d) % m);
        path += '0' + d;
    }
}

int main() {
    cin >> n;
    m = 1 << (n - 1);
    walk(0);
    path += string(n - 1, '0');
    reverse(path.begin(), path.end());
    // 走完一圈，又回到 n - 1 个 0，所以最后面也是 n - 1 个 0。接成一圈以后，和开头的是同一份，不用再写
    cout << (1 << n) << " " << path.substr(0, 1 << n) << "\n";
    return 0;
}
