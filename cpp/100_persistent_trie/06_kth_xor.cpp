// x 有 n 个数，y 有 m 个数，画一张表：第 i 行第 j 列，放 x[i] ^ y[j]。
// q 次问：第 u 行到第 d 行、第 l 列到第 r 列里，第 k 大的是几？
// 对应原库：class159/Code06_XorOperation1.java、class159/Code06_XorOperation2.java
// 测试链接：https://www.luogu.com.cn/problem/P5795
//
// 输入：第一行 n、m（最大 1000、3 × 10^5）；第二行 n 个数；第三行 m 个数；再一行 q（最大 500）；
//       后面 q 行，每行 u、d、l、r、k。每个数都比 2^31 小
// 输出：每次问，打印一行
// 样例输入：
// 3 3
// 1 2 4
// 7 6 5
// 3
// 1 2 1 2 2
// 1 2 1 3 4
// 2 3 2 3 4
// 样例输出：
// 6
// 5
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 1005, M = 300005, B = 31, T = M * (B + 1);

int x[N];
int s[N], t[N];  // 第 i 行的 x[i]，在第 l - 1 棵里走到了 s[i]，在第 r 棵里走到了 t[i]
int root[M];     // root[j]：前 j 个 y
int tr[T][2], cnt[T], tot;

int add(int i, int v) {
    int head = ++tot, j = head;
    cnt[j] = cnt[i] + 1;
    for (int b = B - 1; b >= 0; b--) {
        int c = v >> b & 1;
        tr[j][c ^ 1] = tr[i][c ^ 1];
        tr[j][c] = ++tot;
        i = tr[i][c], j = tr[j][c];
        cnt[j] = cnt[i] + 1;
    }
    return head;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> x[i];
    for (int j = 1; j <= m; j++) {
        int y;
        cin >> y;
        root[j] = add(root[j - 1], y);
    }
    cin >> q;
    while (q--) {
        int u, d, l, r, k;
        cin >> u >> d >> l >> r >> k;
        for (int i = u; i <= d; i++) s[i] = root[l - 1], t[i] = root[r];
        int ans = 0;
        for (int b = B - 1; b >= 0; b--) {
            int c = 0;  // 这一位能是 1 的，一共有几个：每一行都看相反的一边
            for (int i = u; i <= d; i++) {
                int o = (x[i] >> b & 1) ^ 1;
                c += cnt[tr[t[i]][o]] - cnt[tr[s[i]][o]];
            }
            bool one = k <= c;  // 这一位是 1 的都比是 0 的大。够 k 个，第 k 大的这一位就是 1
            if (one) ans |= 1 << b;
            else k -= c;  // 不够，这 c 个都比它大，先去掉
            // 每一行都往同一种走：都走相反的，或者都走一样的
            for (int i = u; i <= d; i++) {
                int o = (x[i] >> b & 1) ^ one;
                s[i] = tr[s[i]][o], t[i] = tr[t[i]][o];
            }
        }
        cout << ans << "\n";
    }
    return 0;
}
