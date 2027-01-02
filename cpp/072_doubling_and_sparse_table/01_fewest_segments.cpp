// 数轴上有 n 条线段。每次问：最少用几条，能把 x 到 y 全部盖住（中间一点缝都不能有）？盖不住就是 -1
// 对应原库：class117 的讲义（原库没有这个的代码）
// 测试链接：https://www.luogu.com.cn/problem/CF1175E
//
// 输入：第一行 n、m（最大 200000）；下面 n 行，每行一条线段的左头和右头（0 到 500000）；下面 m 行，每行 x y（x < y）
// 输出：每次问，输出一行
// 样例输入：
// 7 3
// 0 3
// 2 4
// 3 5
// 4 7
// 5 6
// 6 9
// 8 10
// 0 10
// 0 6
// 3 7
// 样例输出：
// 5
// 3
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, H = 18;  // 最多跳 20 万步，2 的 18 次方就超过了，所以记 1、2、4……2 的 17 次方步，一共 18 层
int n, m;
int to[H][N];  // to[p][i]：从 i 出发，跳 2 的 p 次方步，最远能到哪里

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    // 用一条线段，就是跳一步：从 i 跳到包着 i 的线段里，最靠右的右头
    for (int i = 0; i < n; i++) {
        int l, r;
        cin >> l >> r;
        to[0][l] = max(to[0][l], r);
    }
    for (int i = 0; i < N; i++) {
        to[0][i] = max(to[0][i], i);                    // 没有线段可以用，就只能停在原地
        if (i) to[0][i] = max(to[0][i], to[0][i - 1]);  // 从 i - 1 能跳到的地方，如果比 i 远，从 i 也能跳到
    }
    // 跳 8 步，就是先跳 4 步，再跳 4 步
    for (int p = 1; p < H; p++)
        for (int i = 0; i < N; i++) to[p][i] = to[p - 1][to[p - 1][i]];
    while (m--) {
        int x, y, ans = 0;
        cin >> x >> y;
        // 从大到小试。跳了还到不了 y，就跳。到了就不跳：只知道这么多步够了，不知道是不是最少
        for (int p = H - 1; p >= 0; p--)
            if (to[p][x] < y) {
                x = to[p][x];
                ans += 1 << p;
            }
        // 现在停在"再跳一步就到"的地方。再跳一步还到不了，就是永远到不了
        cout << (to[0][x] >= y ? ans + 1 : -1) << "\n";
    }
    return 0;
}
