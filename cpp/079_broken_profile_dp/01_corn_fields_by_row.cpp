// 种草：有几种种法。写法 1：一行一行地填
// 对应原库：class125/Code01_CornFields1.java
// 测试链接：https://www.luogu.com.cn/problem/P1879
//
// 输入：第一行 n m；接着 n 行，每行 m 个数，1 能种草，0 不能。种了草的两格，不能上下左右挨着
// 输出：一共有几种种法，对 1 亿取余。一格都不种，也算一种
// 样例输入：
// 2 3
// 1 1 1
// 0 1 0
// 样例输出：
// 9

#include <bits/stdc++.h>
using namespace std;

const int MOD = 100000000;
int n, m, can[12];           // can[i]：第 i 行能种的格子，第 j 位是第 j 列
int f[1 << 12], g[1 << 12];  // f[t]：上一行种成 t，有几种

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++)
        for (int j = 0, x; j < m; j++) {
            cin >> x;
            can[i] |= x << j;
        }
    vector<int> rows;  // 左右不挨着的行。12 列一共 4096 种，只剩 377 种
    for (int s = 0; s < 1 << m; s++)
        if (!(s & s << 1)) rows.push_back(s);
    f[0] = 1;  // 第 0 行的上面，当作什么都没种
    for (int i = 0; i < n; i++) {
        fill(g, g + (1 << m), 0);
        for (int s : rows) {
            if (s & ~can[i]) continue;  // 种在了不能种的地方
            for (int t : rows)
                if (!(s & t)) g[s] = (g[s] + f[t]) % MOD;  // 上一行是 t，上下不能挨着
        }
        swap(f, g);
    }
    int ans = 0;
    for (int s = 0; s < 1 << m; s++) ans = (ans + f[s]) % MOD;
    cout << ans << "\n";
    return 0;
}
