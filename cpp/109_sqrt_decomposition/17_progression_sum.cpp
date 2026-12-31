// n 个数。问 q 次：从第 s 个开始，每隔 d 个取一个，一共取 k 个。
// 取到的第 1 个乘 1，第 2 个乘 2……第 k 个乘 k，加起来是多少
// 对应原库：class175/Code03_SumOfProgression1.java、class175/Code03_SumOfProgression2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1921F
//
// 输入：第一行 t，有几组数据。每组第一行 n、q；第二行 n 个数（-10^8 到 10^8）；后面 q 行，每行 s、d、k
//       不会取到第 n 个的外面去。所有的 n 加起来最大 10^5，所有的 q 加起来最大 2 * 10^5
// 输出：每组一行，q 个答案
// 样例输入：
// 2
// 3 3
// 1 1 2
// 1 2 2
// 2 2 1
// 1 1 2
// 5 3
// 1 2 3 4 5
// 1 2 3
// 2 3 2
// 1 1 5
// 样例输出：
// 5 1 3
// 22 12 55

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, B = 300;

struct Ask {
    int s, k, i;  // 从哪里开始，取几个，第几个问
};

int n, q;
int a[N];
vector<Ask> que[N];  // que[d]：d 一样的问，放在一起
long long ans[N * 2];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> q;
        for (int i = 1; i <= n; i++) cin >> a[i], que[i].clear();
        for (int i = 0; i < q; i++) {
            int s, d, k;
            cin >> s >> d >> k;
            que[d].push_back({s, k, i});
        }
        for (int d = 1; d <= n; d++) {
            if (que[d].empty()) continue;
            if (d < B) {
                // f[i] = a[i] + a[i + d] + a[i + 2d] + ……，一直加到最后。超过 n 的，都是 0
                // g[i] = a[i] * 1 + a[i + d] * 2 + a[i + 2d] * 3 + ……，一直加到最后
                vector<long long> f(n + d + 1), g(n + d + 1);
                for (int i = n; i >= 1; i--) {
                    f[i] = f[i + d] + a[i];
                    g[i] = g[i + d] + f[i];  // 往后挪一格，后面的每一个，都要多乘 1，就是多加一个 f
                }
                for (auto [s, k, i] : que[d]) {
                    int e = s + d * k;                  // 第一个不要的
                    ans[i] = g[s] - (g[e] + f[e] * k);  // 从 e 开始的，在 g[s] 里乘的是 k + 1、k + 2……
                }
            } else {
                for (auto [s, k, i] : que[d]) {
                    ans[i] = 0;
                    for (int j = 1; j <= k; j++, s += d) ans[i] += (long long)a[s] * j;
                }
            }
        }
        for (int i = 0; i < q; i++) cout << ans[i] << " \n"[i == q - 1];
    }
    return 0;
}
