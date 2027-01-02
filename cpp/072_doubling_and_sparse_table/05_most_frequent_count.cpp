// n 个数，已经从小到大排好了。每次问：第 l 个到第 r 个里，出现最多的数，出现了几次？
// 对应原库：class117/Code04_FrequentValues1.java、class117/Code04_FrequentValues2.java
// 测试链接：https://www.luogu.com.cn/problem/UVA11235
//
// 输入：有很多组。每组第一行 n、m（最大 100000）；第二行 n 个数（-100000 到 100000）；下面 m 行，每行 l r。最后一行是 0
// 输出：每次问，输出一行
// 样例输入：
// 10 3
// -1 -1 1 1 1 1 3 10 10 10
// 2 3
// 1 10
// 5 10
// 0
// 样例输出：
// 1
// 4
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, H = 17;
int n, m, a[N];
int last[N];   // last[i]：和第 i 个一样的数，最后一个在哪里
int mx[H][N];  // mx[0][i]：和第 i 个一样的，到第 i 个为止，有几个。上面几层是它们的最大值

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n && n) {
        cin >> m;
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            mx[0][i] = i > 1 && a[i] == a[i - 1] ? mx[0][i - 1] + 1 : 1;
        }
        for (int i = n; i >= 1; i--) last[i] = i < n && a[i] == a[i + 1] ? last[i + 1] : i;
        for (int p = 1; p < H; p++)
            for (int i = 1; i + (1 << p) - 1 <= n; i++)
                mx[p][i] = max(mx[p - 1][i], mx[p - 1][i + (1 << (p - 1))]);
        while (m--) {
            int l, r;
            cin >> l >> r;
            // 和第 l 个一样的，可能有一些在 l 的左边，不能算，所以单独数
            int e = min(last[l], r), ans = e - l + 1;
            if (e < r) {  // 后面的每一种，都是从头开始的，mx[0] 就是准的
                int p = __lg(r - e);
                ans = max({ans, mx[p][e + 1], mx[p][r - (1 << p) + 1]});
            }
            cout << ans << "\n";
        }
    }
    return 0;
}
