// n 头牛排成一排，身高不会变。每次问：第 l 头到第 r 头里，最高的比最矮的高多少？
// 对应原库：class117/Code02_SparseTableMaximumMinimum.java
// 测试链接：https://www.luogu.com.cn/problem/P2880
//
// 输入：第一行 n（最大 50000）、m（最大 180000）；下面 n 行，每行一个身高（最大 10^6）；下面 m 行，每行 l r
// 输出：每次问，输出一行
// 样例输入：
// 6 3
// 1
// 7
// 3
// 4
// 2
// 5
// 1 5
// 4 6
// 2 2
// 样例输出：
// 6
// 3
// 0

#include <bits/stdc++.h>
using namespace std;

const int N = 50005, H = 16;  // 2 的 16 次方超过了 5 万，所以长度是 1、2、4……2 的 15 次方，一共 16 层
int n, m;
int mx[H][N], mn[H][N];  // mx[p][i]：从第 i 个开始，一共 2 的 p 次方个数里，最大的

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> mx[0][i];
        mn[0][i] = mx[0][i];
    }
    for (int p = 1; p < H; p++)
        for (int i = 1; i + (1 << p) - 1 <= n; i++) {
            int j = i + (1 << (p - 1));  // 切成一样长的两半，后一半从 j 开始
            mx[p][i] = max(mx[p - 1][i], mx[p - 1][j]);
            mn[p][i] = min(mn[p - 1][i], mn[p - 1][j]);
        }
    while (m--) {
        int l, r;
        cin >> l >> r;
        int p = __lg(r - l + 1);   // 不超过长度的，最大的 2 的 p 次方
        int j = r - (1 << p) + 1;  // 一段从 l 开始，一段到 r 结束。中间会重叠，可是最大的数看两次也不要紧
        cout << max(mx[p][l], mx[p][j]) - min(mn[p][l], mn[p][j]) << "\n";
    }
    return 0;
}
