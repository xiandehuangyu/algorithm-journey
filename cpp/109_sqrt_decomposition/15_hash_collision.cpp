// n 个数，编号 1 到 n。m 次操作：问编号除以 x 余 y 的那些数，加起来是多少；或者把其中一个数改掉
// 对应原库：class175/Code01_HashCollision1.java、class175/Code01_HashCollision2.java
// 测试链接：https://www.luogu.com.cn/problem/P3396
//
// 输入：第一行 n、m（最大都是 15 万）；第二行 n 个数（1 到 1000）；后面 m 行，有两种：
//       A x y：问编号除以 x 余 y 的那些数，加起来是多少（x 小于 n）
//       C x y：把第 x 个数改成 y
// 输出：每问一行，加起来是多少
// 样例输入：
// 10 5
// 1 2 3 4 5 6 7 8 9 10
// A 2 1
// C 1 20
// A 3 1
// C 5 1
// A 5 0
// 样例输出：
// 25
// 41
// 11

#include <bits/stdc++.h>
using namespace std;

const int N = 150005, B = 300;

int n, m;
int a[N];           // a[0] 一直是 0，问余 0 的时候，从 0 开始跳也没关系
long long s[B][B];  // s[x][y]：编号除以 x 余 y 的那些数，加起来是多少。只给小于 B 的 x 算好

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int x = 1; x < B; x++)
        for (int i = 1; i <= n; i++) s[x][i % x] += a[i];
    while (m--) {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'C') {
            for (int k = 1; k < B; k++) s[k][x % k] += y - a[x];  // 每个小的 k，都只有一个格子要改
            a[x] = y;
        } else if (x < B) {
            cout << s[x][y] << "\n";
        } else {
            long long ans = 0;
            for (int i = y; i <= n; i += x) ans += a[i];  // 一次跳 x 格，没几步就跳完了
            cout << ans << "\n";
        }
    }
    return 0;
}
