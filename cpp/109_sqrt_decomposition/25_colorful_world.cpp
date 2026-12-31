// n 个数。m 次操作：第 l 个到第 r 个里，比 x 大的，都减去 x；或者问，第 l 个到第 r 个里，有几个 x
// 对应原库：class174/Code03_ColorfulWorld1.java、class174/Code03_ColorfulWorld2.java
// 测试链接：https://www.luogu.com.cn/problem/P4117
//
// 输入：第一行 n（最大 10^6）、m（最大 5 * 10^5）；第二行 n 个数；后面 m 行，有两种：
//       1 l r x：第 l 个到第 r 个里，比 x 大的，都减去 x
//       2 l r x：问第 l 个到第 r 个里，有几个 x
//       数和 x 都在 0 到 10^5 + 1 之间。内存只有 64 MB
// 输出：每问一行，有几个 x
// 样例输入：
// 5 6
// 1 5 5 5 8
// 2 2 5 5
// 1 2 4 3
// 2 2 5 2
// 2 2 5 5
// 1 3 5 1
// 2 1 5 1
// 样例输出：
// 3
// 3
// 0
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005, M = 500005, V = 100005, B = 1000;

int n, m;
int a[N];     // 第 i 个数在第几堆。同一块里，一样的数在同一堆
int zero[N];  // 前 i 个数里，有几个 0
int op[M], l[M], r[M], x[M], ans[M];

// 下面这些，只管现在做的这一块
int lazy;    // 第 v 堆里的数，真正是 v - lazy
int mx;      // 这一块里的数，都不超过 mx
int cnt[V];  // 每一堆有几个
int f[V];    // 第 v 堆，倒进了第几堆

int find(int v) {
    while (f[v] != v) v = f[v] = f[f[v]];
    return v;
}

// 第 u 堆，全都倒进第 v 堆
void pour(int u, int v) {
    f[u] = v;
    cnt[v] += cnt[u];
    cnt[u] = 0;
}

// 整块里，比 c 大的都减去 c。两种办法，哪种要动的少，就用哪种
void sub(int c) {
    if (c * 2 <= mx) {  // 全都减 c，本来不用减的 1 到 c，再加回去
        for (int v = lazy + 1; v <= lazy + c; v++) pour(v, v + c);
        lazy += c;
        mx -= c;
    } else {  // 比 c 大的，一堆一堆往下搬
        for (int v = lazy + c + 1; v <= lazy + mx; v++) pour(v, v - c);
        mx = c;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i], zero[i + 1] = zero[i] + (a[i] == 0);
    for (int i = 0; i < m; i++) {
        cin >> op[i] >> l[i] >> r[i] >> x[i];
        l[i]--, r[i]--;
        // 0 永远是 0，别的数也不会变成 0，所以问有几个 0，前缀和就够了
        if (op[i] == 2 && x[i] == 0) ans[i] = zero[r[i] + 1] - zero[l[i]];
    }
    // 一块一块地做：这一块，把所有的操作都做完，再去做下一块。这样 cnt 和 f 只要一份
    for (int s = 0; s < n; s += B) {
        int e = min(n, s + B) - 1;  // 这一块是位置 s 到 e
        lazy = 0;
        mx = *max_element(a + s, a + e + 1);
        for (int v = 0; v <= mx; v++) f[v] = v, cnt[v] = 0;
        for (int i = s; i <= e; i++) cnt[a[i]]++;
        for (int k = 0; k < m; k++) {
            if (r[k] < s || e < l[k] || x[k] == 0 || x[k] > mx) continue;  // 不在这一块，或者什么都不会发生
            if (l[k] <= s && e <= r[k]) {
                if (op[k] == 1) sub(x[k]);
                else ans[k] += cnt[x[k] + lazy];
                continue;
            }
            for (int i = max(l[k], s); i <= min(r[k], e); i++) {
                int v = find(a[i]);
                if (op[k] == 2) {
                    ans[k] += v - lazy == x[k];
                } else if (v - lazy > x[k]) {
                    cnt[v]--;
                    cnt[v - x[k]]++;
                    a[i] = v - x[k];
                }
            }
        }
    }
    for (int k = 0; k < m; k++)
        if (op[k] == 2) cout << ans[k] << "\n";
    return 0;
}
