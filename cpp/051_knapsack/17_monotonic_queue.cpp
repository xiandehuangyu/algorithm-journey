// 每种宝物有价值、重量和件数。背包最多装 t，最大价值是多少（多重背包，单调队列，最快）
// 对应原库：class075/Code04_BoundedKnapsackWithMonotonicQueue.java
// 测试链接：https://www.luogu.com.cn/problem/P1776 （整个文件直接提交）
//
// 输入：第一行 n t（几种、能装多重），接下来 n 行，每行三个数：价值、重量、件数
// 输出：最大价值
// 样例输入：
// 4 20
// 3 9 3
// 5 9 1
// 9 4 2
// 8 1 3
// 样例输出：
// 47

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, t;
    cin >> n >> t;
    vector<int> dp(t + 1), old(t + 1), q(t + 1);  // old 是上一行；q 是单调队列，存的是"第几格"
    for (int i = 0; i < n; i++) {
        int v, w, c;
        cin >> v >> w >> c;
        old = dp;
        // 每次跳 w，所以余数一样的格子才有关系。一组一组来，这一组的第 x 格是 mod + x * w
        for (int mod = 0; mod < w && mod <= t; mod++) {
            // 从第 y 格走到第 x 格，要拿 x - y 件：old[第 y 格] + (x - y) * v。
            // 和 x 没有关系的部分是 old[第 y 格] - y * v，就在窗口里求它的最大值
            auto key = [&](int y) { return old[mod + y * w] - y * v; };
            int l = 0, r = 0;
            for (int x = 0; mod + x * w <= t; x++) {
                while (l < r && key(q[r - 1]) <= key(x)) r--;  // 没有新来的大，又比它先过期，没用了
                q[r++] = x;
                if (q[l] < x - c) l++;  // 最多拿 c 件，太远的过期了
                dp[mod + x * w] = key(q[l]) + x * v;
            }
        }
    }
    cout << dp[t] << "\n";
    return 0;
}
