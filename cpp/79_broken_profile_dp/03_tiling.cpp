// 用 1×2 的瓷砖，把 n 行 m 列铺满，有几种铺法
// 对应原库：class125/Code02_PavingTile1.java、class125/Code02_PavingTile2.java
// 测试链接：http://poj.org/problem?id=2411
// 测试链接：https://www.luogu.com.cn/problem/P10975
//
// 输入：很多行，每行 n m，最后一行是 0 0
// 输出：每组一行，有几种铺法
// 样例输入：
// 2 3
// 2 11
// 4 11
// 0 0
// 样例输出：
// 3
// 144
// 51205
//
// POJ 的编译器很老，所以不用 bits/stdc++.h，也不用新的写法

#include <algorithm>
#include <cstring>
#include <iostream>
using namespace std;

// 轮廓线 s：第 c 位是 1，就是第 c 列下一个要填的格子，已经被占了
long long f[1 << 11], g[1 << 11];

int main() {
    int n, m;
    while (cin >> n >> m && n) {
        memset(f, 0, sizeof f);
        f[0] = 1;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                memset(g, 0, sizeof g);
                for (int s = 0; s < 1 << m; s++) {
                    if (!f[s]) continue;
                    if (s >> j & 1) {  // 这一格已经被占了，不用放。它的下面还空着
                        g[s & ~(1 << j)] += f[s];
                        continue;
                    }
                    g[s | 1 << j] += f[s];  // 竖着放：它的下面也被占了
                    // 横着放：右边那一格要是空的，放了就被占了
                    if (j + 1 < m && !(s >> (j + 1) & 1)) g[s | 1 << (j + 1)] += f[s];
                }
                memcpy(f, g, sizeof f);
            }
        cout << f[0] << "\n";  // 铺完最后一行，不能有伸到外面去的
    }
    return 0;
}
