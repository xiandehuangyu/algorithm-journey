// m×n 的格子里住人，每格最多一个。内向的本来有 120，每有一个邻居减 30；外向的本来有 40，每有一个邻居加 20
// 不用所有人都住进来，幸福感加起来最多多少
// 对应原库：class126/Code01_GridHappiness.java
// 测试链接：https://leetcode.cn/problems/maximize-grid-happiness/
//
// 输入：一行四个数，m n，内向的有几个，外向的有几个。m 和 n 最大 5，人数最大 6
// 输出：最多多少
// 样例输入：
// 3 1 2 1
// 样例输出：
// 260

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int getMaxGridHappiness(int m, int n, int in, int ex) {
    // 每格有三种：0 空着，1 内向的，2 外向的
    const int base[3] = {0, 120, 40};
    // w[x][y]：x 和 y 挨着，两个人一共变多少。两个内向的，各减 30，就是 -60
    const int w[3][3] = {{0, 0, 0}, {0, -60, -10}, {0, -10, 40}};
    int pw[6] = {1};
    for (int j = 1; j <= n; j++) pw[j] = pw[j - 1] * 3;
    // f[s][p][q]：轮廓线是 s，住了 p 个内向的、q 个外向的，最多多少
    // 每个人最少是 0，加起来不会是负数，所以用 -1 表示不可能
    static int f[243][7][7], g[243][7][7];
    memset(f, -1, sizeof f);
    f[0][0][0] = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) {
            memset(g, -1, sizeof g);
            for (int s = 0; s < pw[n]; s++) {
                int up = s / pw[j] % 3, left = j > 0 ? s / pw[j - 1] % 3 : 0;
                for (int x = 0; x < 3; x++) {
                    int t = s + (x - up) * pw[j], add = base[x] + w[x][up] + w[x][left];
                    int dp = x == 1, dq = x == 2;  // 内向的多一个，还是外向的多一个
                    for (int p = 0; p + dp <= in; p++)
                        for (int q = 0; q + dq <= ex; q++) {
                            if (f[s][p][q] < 0) continue;
                            int& best = g[t][p + dp][q + dq];
                            best = max(best, f[s][p][q] + add);
                        }
                }
            }
            memcpy(f, g, sizeof f);
        }
    int ans = 0;
    for (auto& a : f)
        for (auto& b : a)
            for (int x : b) ans = max(ans, x);
    return ans;
}
// ===== 提交区结束 =====

int main() {
    int m, n, in, ex;
    cin >> m >> n >> in >> ex;
    cout << getMaxGridHappiness(m, n, in, ex) << "\n";
    return 0;
}
