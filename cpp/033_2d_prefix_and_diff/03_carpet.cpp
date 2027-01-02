// n * n 的格子上铺了 m 块地毯，每块给出左上角和右下角，问每个格子被几块地毯盖住
// 对应原库：class048/Code03_DiffMatrixLuogu.java
// 测试链接：https://www.luogu.com.cn/problem/P3397
//
// 输入：第一行 n m；接下来 m 行，每行 x1 y1 x2 y2（n, m <= 1000）
// 输出：n 行，每行 n 个数
// 样例输入：
// 5 3
// 2 2 3 3
// 3 3 5 5
// 1 2 1 4
// 样例输出：
// 0 1 1 1 0
// 0 1 1 0 0
// 0 1 2 1 1
// 0 0 1 1 1
// 0 0 1 1 1

#include <bits/stdc++.h>
using namespace std;

const int N = 1005;  // 会用到 n + 1，所以多开几个
int n, m, d[N][N];

// 给 (a, b) 到 (c, e) 的矩形都加上 k，只改四个角
void add(int a, int b, int c, int e, int k) {
    d[a][b] += k;          // 右下方的所有格子都加上了 k，加多了
    d[c + 1][b] -= k;      // 下面多加的，减掉
    d[a][e + 1] -= k;      // 右边多加的，减掉
    d[c + 1][e + 1] += k;  // 右下角减了两次，加回来
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    while (m--) {
        int a, b, c, e;
        cin >> a >> b >> c >> e;
        add(a, b, c, e, 1);
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            // 还原就是做一次二维前缀和，直接在原数组上改，不用另外开一个
            d[i][j] += d[i - 1][j] + d[i][j - 1] - d[i - 1][j - 1];
            cout << d[i][j] << " ";
        }
        cout << "\n";
    }
    return 0;
}
