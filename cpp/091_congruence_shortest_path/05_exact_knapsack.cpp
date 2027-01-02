// n 种物品，每种都有体积和价值，可以用任意多个。q 次询问，每次给出背包有多大，要正好装满，价值最大是多少
// 对应原库：class143/Code05_Knapsack.java
// 测试链接：https://www.luogu.com.cn/problem/P9140
//
// 输入：第一行 n q（n 最大 50，q 最大 10^5）；接着 n 行，每行体积（最大 10^5）和价值（最大 10^6）；接着 q 行，背包有多大（10^11 到 10^12）
// 输出：每次询问，最大的价值。装不满，打印 -1
// 样例输入：
// 2 2
// 6 10
// 8 15
// 100000000001
// 100000000002
// 样例输出：
// -1
// 187500000000

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
const long long INF = 1e18;
int n, q, w[55], c[55];
long long dist[N];  // dist[i]：背包的大小除以 x 余 i，先全用最划算的，再换掉几个来装满，最多能多赚多少（可以是负数）

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    int b = 1;  // 最划算的物品：价值 ÷ 体积最大
    for (int i = 1; i <= n; i++) {
        cin >> w[i] >> c[i];
        if ((long long)c[i] * w[b] > (long long)c[b] * w[i]) b = i;  // 不用小数：两边交叉着乘，再比
    }
    long long x = w[b], y = c[b];
    fill(dist, dist + x, -INF);
    dist[0] = 0;  // 正好全用最划算的，不用换
    for (int i = 1; i <= n; i++) {
        int d = __gcd(w[i], w[b]);
        for (int j = 0; j < d; j++) {
            int u = j;
            for (int k = 1; k <= x / d * 2; k++) {
                int v = (u + w[i]) % x;
                // 多放一个 i：多了 c[i]；要拿走 (u + w[i]) / x 个最划算的，才装得下
                if (dist[u] != -INF) dist[v] = max(dist[v], dist[u] + c[i] - (u + w[i]) / x * y);
                u = v;
            }
        }
    }
    while (q--) {
        long long V;
        cin >> V;
        if (dist[V % x] == -INF) cout << "-1\n";
        else cout << V / x * y + dist[V % x] << "\n";
    }
    return 0;
}
