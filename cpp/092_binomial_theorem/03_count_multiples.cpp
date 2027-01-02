// C(i, j) 是从 i 个里选 j 个，有几种。给定 k，t 次询问，每次给出 n 和 m：
// i 从 0 到 n，j 从 0 到 i 和 m 里小的那个，有几个 C(i, j) 是 k 的倍数
// 对应原库：class144/Code03_CombinationNumber.java
// 测试链接：https://www.luogu.com.cn/problem/P2822
//
// 输入：第一行 t k（t 最大 10^4，k 从 2 到 21）；接着 t 行，每行 n m（最大 2000）
// 输出：每次询问，有几个
// 样例输入：
// 2 5
// 4 5
// 6 7
// 样例输出：
// 0
// 7

#include <bits/stdc++.h>
using namespace std;

const int N = 2000;
int t, k;
int c[N + 1][N + 1];  // c[i][j]：C(i, j) 除以 k 的余数
int s[N + 1][N + 1];  // s[i][j]：第 0 到 i 行、第 0 到 j 列里，有几个是 k 的倍数

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> t >> k;
    // k 不一定是质数，不能用逆元。杨辉三角只有加法，一边加一边取余就行
    for (int i = 0; i <= N; i++) {
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; j++) c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % k;
    }
    // 二维前缀和。第 0 行、第 0 列都是 1，不是 k 的倍数，所以都是 0，从 1 开始算
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++) {
            s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1];
            if (j <= i && c[i][j] == 0) s[i][j]++;  // j 比 i 大的格子也是 0，那里没有数，不能算
        }
    while (t--) {
        int n, m;
        cin >> n >> m;
        cout << s[n][m] << "\n";
    }
    return 0;
}
