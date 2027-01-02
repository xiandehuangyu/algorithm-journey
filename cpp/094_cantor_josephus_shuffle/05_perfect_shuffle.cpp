// n 个数，n 是双数。左一半 L1、L2、L3……，右一半 R1、R2、R3……，改成 R1、L1、R2、L2、R3、L3……
// 要求 O(n)，而且不能用另外的数组
// 对应原库：class146/Code05_PerfectShuffle.java
// 测试链接：无
//
// 输入：第一行 n（双数，最大 10^6）；第二行 n 个数
// 输出：改好以后的
// 样例输入：
// 8
// 1 2 3 4 5 6 7 8
// 样例输出：
// 5 1 6 2 7 3 8 4

#include <bits/stdc++.h>
using namespace std;

// 把 a[0] 到 a[n-1] 改好，n 是双数
void shuffleBlock(int* a, int n) {
    while (n > 0) {
        // 长度是 3 的几次方减 1 的，才知道每个圈从哪里开始。每次都切最长的一块
        int p = 3;
        while (p * 3 - 1 <= n) p *= 3;
        int len = p - 1, half = len / 2;
        // 这一块要有左边的前 half 个，和右边的前 half 个。中间隔着左边剩下的，把它们和右边的前 half 个换一下
        rotate(a + half, a + n / 2, a + n / 2 + half);
        // 从 1 开始数，第 i 个要去第 i * 2 % p 个。每个圈从 1、3、9……开始，拿着一个数，转一圈
        for (int s = 1; s < p; s *= 3) {
            int i = s, x = a[s - 1];
            do {
                i = i * 2 % p;
                swap(x, a[i - 1]);  // 手里的放下，原来的拿起来
            } while (i != s);
        }
        a += len;
        n -= len;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    shuffleBlock(a.data(), n);
    for (int i = 0; i < n; i++) cout << a[i] << (i == n - 1 ? "\n" : " ");
    return 0;
}
