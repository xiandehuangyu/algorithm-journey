// 一张 n 行 m 列的表，一开始都是 0。两种操作：一个矩形里全部加上 v；求一个矩形里所有数的和
// 对应原库：class108/Code05_TwoDimensionIntervalAddIntervalQuery1.java、class108/Code05_TwoDimensionIntervalAddIntervalQuery2.java
// 测试链接：https://www.luogu.com.cn/problem/P4514
//
// 输入：第一行 X n m（最大都是 2048）；下面到文件结束，每行一个操作：L a b c d v 是加，k a b c d 是求和。
//       左上角是 (a, b)，右下角是 (c, d)，从 1 开始数
// 输出：每次求和，输出一行，答案不超过 int
// 样例输入：
// X 3 3
// L 1 1 2 2 5
// L 2 2 3 3 1
// k 1 2 3 3
// k 2 2 2 2
// 样例输出：
// 14
// 6

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 2055;
int n, m;
// d 是二维差分。四个树状数组，分别放 d、i * d、j * d、i * j * d。
// 每次都是四个一起用，所以放在一起，挨得近，读起来快
struct Node {
    ll a, b, c, d;
} t[N][N];

// 差分的 (x, y) 加上 v
void add(int x, int y, ll v) {
    ll b = x * v, c = y * v, d = x * y * v;
    for (int i = x; i <= n; i += i & -i)
        for (int j = y; j <= m; j += j & -j) {
            t[i][j].a += v;
            t[i][j].b += b;
            t[i][j].c += c;
            t[i][j].d += d;
        }
}

// 从左上角到 (x, y)，整个矩形的和
ll sum(int x, int y) {
    ll a = 0, b = 0, c = 0, d = 0;
    for (int i = x; i > 0; i -= i & -i)
        for (int j = y; j > 0; j -= j & -j) {
            a += t[i][j].a;
            b += t[i][j].b;
            c += t[i][j].c;
            d += t[i][j].d;
        }
    // d[i][j] 被用到了 (x + 1 - i) * (y + 1 - j) 次，乘开就是这四项
    return (x + 1) * (y + 1) * a - (y + 1) * b - (x + 1) * c + d;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    char op;
    cin >> op >> n >> m;
    int a, b, c, d, v;
    while (cin >> op >> a >> b >> c >> d) {
        if (op == 'L') {
            cin >> v;
            // 二维差分：四个角各改一下
            add(a, b, v);
            add(a, d + 1, -v);
            add(c + 1, b, -v);
            add(c + 1, d + 1, v);
        } else {
            cout << sum(c, d) - sum(a - 1, d) - sum(c, b - 1) + sum(a - 1, b - 1) << "\n";
        }
    }
    return 0;
}
