// n 个数，都是 1 到 200。每个数，都不超过左边和右边里大的那个。丢了的数写成 0，有几种补法
// 对应原库：class132/Code03_WaysOfRevert1.java、class132/Code03_WaysOfRevert2.java
// 测试链接：https://www.nowcoder.com/practice/49c5284278974cbda474ec13d8bd86a9
//
// 输入：第一行 n；第二行 n 个数，0 是丢了的。n 是 3 到 1 万。可能有好几组
// 输出：每组一行，有几种补法，对 998244353 取余
// 样例输入：
// 4
// 3 0 0 2
// 5
// 2 2 0 1 1
// 样例输出：
// 199
// 2

#include <bits/stdc++.h>
using namespace std;

const int V = 200, MOD = 998244353;
// f[v][1]：最后一个数是 v，左边的不比它小，它已经行了。f[v][0]：左边的比它小，要靠右边的。都是有几种
long long f[V + 1][2], g[V + 1][2];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, x;
    while (cin >> n) {
        cin >> x;
        // 第一个数，左边没有，只能靠右边的
        for (int v = 1; v <= V; v++) f[v][0] = x == 0 || x == v, f[v][1] = 0;
        for (int i = 2; i <= n; i++) {
            cin >> x;
            // 从小到大走。s：左边的数比 v 小的，一共有几种。它可以靠 v，一定行了；v 要靠右边的
            long long s = 0;
            for (int v = 1; v <= V; v++) {
                g[v][0] = s;
                s = (s + f[v][0] + f[v][1]) % MOD;
            }
            // 从大到小走。s：左边的数比 v 大的，一共有几种。它靠不上 v，所以要是已经行了的
            s = 0;
            for (int v = V; v >= 1; v--) {
                g[v][1] = (s + f[v][0] + f[v][1]) % MOD;  // 左边的数也是 v，两个互相靠着，都行
                s = (s + f[v][1]) % MOD;
            }
            // 没有丢的，只能是它自己
            for (int v = 1; v <= V; v++)
                for (int t = 0; t < 2; t++) f[v][t] = x == 0 || x == v ? g[v][t] : 0;
        }
        long long ans = 0;  // 最后一个数，右边没有，要已经行了的
        for (int v = 1; v <= V; v++) ans += f[v][1];
        cout << ans % MOD << "\n";
    }
    return 0;
}
