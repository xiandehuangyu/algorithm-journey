// 给一个 n * m 的矩阵，q 次操作，每次给一个子矩阵里的每个数都加上 k，输出最后的矩阵
// 对应原库：class048/Code03_DiffMatrixNowcoder.java
// 测试链接：https://www.nowcoder.com/practice/50e1a93989df42efb0b1dec386fb4ccc
//
// 输入：第一行 n m q；接下来 n 行，每行 m 个数；接下来 q 行，每行 x1 y1 x2 y2 k
//       1 <= n, m <= 1000，1 <= q <= 1e5，每个数和 k 都在 -1e9 到 1e9 之间
// 输出：n 行，每行 m 个数
// 样例输入：
// 2 3 4
// 1 2 3
// 4 5 6
// 1 1 2 2 3
// 1 2 2 3 -1
// 1 1 1 3 4
// 1 1 2 1 1
// 样例输出：
// 9 8 6
// 8 7 5

#include <bits/stdc++.h>
using namespace std;

const int N = 1005;
int n, m, q;
long long d[N][N];  // 1e5 次，每次加 1e9，最大 1e14，要用 long long

void add(int a, int b, int c, int e, int k) {
    d[a][b] += k;
    d[c + 1][b] -= k;
    d[a][e + 1] -= k;
    d[c + 1][e + 1] += k;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> q;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int x;
            cin >> x;
            // 原来就有数，怎么办？把每个数，都看成对一个 1 * 1 的矩形的操作，就不需要另外求差分的公式了
            add(i, j, i, j, x);
        }
    }
    while (q--) {
        int a, b, c, e, k;
        cin >> a >> b >> c >> e >> k;
        add(a, b, c, e, k);
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            d[i][j] += d[i - 1][j] + d[i][j - 1] - d[i - 1][j - 1];
            cout << d[i][j] << " ";
        }
        cout << "\n";
    }
    return 0;
}
