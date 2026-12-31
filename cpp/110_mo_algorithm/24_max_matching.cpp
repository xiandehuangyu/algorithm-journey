// 两排数 a 和 b，一个 z。a 里的一个，和 b 里的一个，加起来不超过 z，就能配成一对。每个数最多配一次。
// 问 m 次：b 只用第 l 个到第 r 个，a 全都能用，最多配几对
// 对应原库：class179/Code04_MaximumMatch1.java、class179/Code04_MaximumMatch2.java
// 测试链接：https://www.luogu.com.cn/problem/P4477
//
// 输入：第一行 a 有几个、b 有几个、z；第二行 a；第三行 b；第四行 m；后面 m 行，每行 l、r。
//       a 最多 152501 个，b 和 m 最多 52501，每个数和 z 都是 1 到 10^9
// 输出：每问一行，最多几对
// 样例输入：
// 4 10 8
// 1 2 4 6
// 6 3 6 2 8 4 9 10 6 8
// 4
// 1 4
// 2 5
// 5 6
// 1 6
// 样例输出：
// 4
// 3
// 1
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 152505, M = 52505, S = 1 << 18;  // S：线段树最下面一排，放得下 0 到 n

int n, k, z, m, B;
int a[N];
int b[M];  // 换成：能用的 a，是最小的几个
struct Ask {
    int l, r, id;
} q[M];
// 线段树。最下面的第 p 格：正好能用前 p 个 a 的有几个，再减 1（第 p 个 a，能带走一个）
int sum[2 * S], mx[2 * S];  // 加起来；从左边开始，加到哪里最大
int ans[M];

// 第 p 格加上 v，一路往上改。不用懒标记，也不用递归
void change(int p, int v) {
    p += S;
    sum[p] += v, mx[p] += v;
    for (p >>= 1; p; p >>= 1) {
        sum[p] = sum[2 * p] + sum[2 * p + 1];
        mx[p] = max(mx[2 * p], sum[2 * p] + mx[2 * p + 1]);
    }
}

bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    return s % 2 ? x.r > y.r : x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k >> z;
    for (int i = 1; i <= n; i++) cin >> a[i];
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= k; i++) {
        int x;
        cin >> x;
        b[i] = upper_bound(a + 1, a + n + 1, z - x) - a - 1;
    }
    cin >> m;
    for (int i = 0; i < m; i++) cin >> q[i].l >> q[i].r, q[i].id = i;
    for (int i = 1; i <= n; i++) sum[S + i] = mx[S + i] = -1;
    for (int i = S - 1; i; i--) {
        sum[i] = sum[2 * i] + sum[2 * i + 1];
        mx[i] = max(mx[2 * i], sum[2 * i] + mx[2 * i + 1]);
    }
    B = max(1, int(k / sqrt(m)));
    sort(q, q + m, before);
    int l = 1, r = 0;
    for (int i = 0; i < m; i++) {
        auto [x, y, id] = q[i];
        while (l > x) change(b[--l], 1);
        while (r < y) change(b[++r], 1);
        while (l < x) change(b[l++], -1);
        while (r > y) change(b[r--], -1);
        ans[id] = y - x + 1 - mx[1];  // mx[1]：配不上的，正好有几个
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
