// 一排格子，编号 0 到 n。从 0 出发，每次往右跳，最少 l 格，最多 r 格。停在哪一格，就得到那一格的分，可能是负的
// 跳到第 n 格的右边，就结束。最多得多少分
// 对应原库：class130/Code01_JumpRight.java
// 测试链接：https://www.luogu.com.cn/problem/P1725
//
// 输入：第一行 n l r；第二行 n + 1 个数，第 0 格到第 n 格的分。n 最大 20 万，分是 -1000 到 1000
// 输出：最多得多少分
// 样例输入：
// 5 2 3
// 0 12 3 11 7 -2
// 样例输出：
// 11

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, BAD = -1e9;  // 到不了的格子。能到的，最少也有 -2 亿分，-10 亿比它小得多
int n, l, r, a[N];
int f[N];  // f[i]：停在第 i 格，最多得多少分
int q[N];  // 单调队列，存第几格。从头到尾，f 越来越小，所以队头最大

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> l >> r;
    for (int i = 0; i <= n; i++) cin >> a[i];
    int h = 0, t = 0;  // 队列里有效的是 q[h] 到 q[t - 1]
    f[0] = a[0];
    for (int i = 1; i <= n; i++) {
        f[i] = BAD;
        if (i < l) continue;
        // 上一次停在 i - r 到 i - l。i 往右一格，这一段的右边多了 i - l，左边可能少一个
        while (h < t && f[q[t - 1]] <= f[i - l]) t--;
        q[t++] = i - l;
        if (q[h] < i - r) h++;
        f[i] = f[q[h]] + a[i];
    }
    // 从最后 r 格，都能一步跳出去
    cout << *max_element(f + n - r + 1, f + n + 1) << "\n";
    return 0;
}
