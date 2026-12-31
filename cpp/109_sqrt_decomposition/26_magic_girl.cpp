// n 个数。m 次操作：把其中一个数改掉；或者问，第 l 个到第 r 个里，有几段连着的数，最大值不超过 v
// 对应原库：class174/Code02_MagicGirl1.java、class174/Code02_MagicGirl2.java
// 测试链接：https://www.luogu.com.cn/problem/P6578
//
// 输入：第一行 n、m（最大都是 3 * 10^5）；第二行 n 个数（1 到 n）；后面 m 行，有两种：
//       1 x y：第 x 个数改成 y（1 到 n）
//       2 l r v：问第 l 个到第 r 个里，有几段连着的数，最大值不超过 v
//       内存只有 64 MB
// 输出：每问一行，有几段
// 样例输入：
// 6 6
// 1 1 4 5 1 4
// 1 1 4
// 2 1 4 2
// 2 1 1 4
// 2 1 5 4
// 1 5 4
// 2 3 3 3
// 样例输出：
// 1
// 1
// 7
// 0

#include <bits/stdc++.h>
using namespace std;

const int N = 300005, B = 800, V = 512;  // 位置 B 个一块，数值 V 个一块

int n, m;
int a[N];
int op[N], l[N], r[N], v[N];  // 改一个数的时候，l 是位置，r 是改成几
long long ans[N];             // 每个问，从左边看到现在，一共有几段
int tail[N];                  // 每个问，从左边看到现在，最后面连着几个不超过 v 的

// 下面这些，只管现在做的这一块
int L, len;                // 从哪个位置开始，有几个数
int ord[B];                // 位置，按数从小到大排
int hi[N / V + 1], lo[N];  // 不超过 c 的，有 hi[c / V] + lo[c] 个：数值在前面几块里的，和在同一块里的
int run[B + 2];            // 连着的一段，两头都记着这一段有几个
struct State {
    int pre, suf, all;  // 开头连着几个，末尾连着几个，块里一共有几段
} g[B + 1];             // g[i]：最小的 i 个放进去以后的样子
bool ok;                // g 是不是对的

bool cmp(int i, int j) { return a[i] < a[j]; }

// 多了 d 个 c。d 是 -1，就是少了一个
void add(int c, int d) {
    int w = c / V, e = min(N, w * V + V);
    for (int i = c; i < e; i++) lo[i] += d;
    for (w++; w <= N / V; w++) hi[w] += d;
}

// 从小到大，一个一个放进去
void build() {
    fill(run, run + len + 2, 0);
    for (int i = 0; i < len; i++) {
        int p = ord[i] - L + 1;
        int x = run[p - 1], y = run[p + 1];  // 左边连着几个，右边连着几个
        run[p - x] = run[p + y] = x + y + 1;
        g[i + 1] = {run[1], run[len], g[i].all + (x + 1) * (y + 1)};
    }
    ok = true;
}

// 第 p 个数改成 c，在排好的里面挪一挪
void change(int p, int c) {
    int i = find(ord, ord + len, p) - ord;
    add(a[p], -1);
    add(c, 1);
    a[p] = c;
    while (i > 0 && cmp(ord[i], ord[i - 1])) swap(ord[i], ord[i - 1]), i--;
    while (i + 1 < len && cmp(ord[i + 1], ord[i])) swap(ord[i], ord[i + 1]), i++;
    ok = false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) {
        cin >> op[i] >> l[i] >> r[i];
        l[i]--;
        if (op[i] == 2) cin >> v[i], r[i]--;
    }
    // 一块一块地做：这一块，把所有的操作都做完，再去做下一块
    for (L = 0; L < n; L += B) {
        len = min(B, n - L);
        for (int i = 0; i < len; i++) ord[i] = L + i, add(a[L + i], 1);
        sort(ord, ord + len, cmp);
        ok = false;
        for (int k = 0; k < m; k++) {
            if (op[k] == 1) {
                if (L <= l[k] && l[k] < L + len) change(l[k], r[k]);
            } else if (l[k] <= L && L + len - 1 <= r[k]) {
                if (!ok) build();  // 改过了，又有人问，才重新算
                auto [pre, suf, all] = g[hi[v[k] / V] + lo[v[k]]];
                ans[k] += all + (long long)tail[k] * pre;
                tail[k] = pre == len ? tail[k] + len : suf;
            } else {
                for (int i = max(L, l[k]); i <= min(L + len - 1, r[k]); i++) {
                    tail[k] = a[i] <= v[k] ? tail[k] + 1 : 0;
                    ans[k] += tail[k];  // 右头是 i 的，有这么多段
                }
            }
        }
        for (int i = 0; i < len; i++) add(a[L + i], -1);  // 做完了，拿掉，给下一块用
    }
    for (int k = 0; k < m; k++)
        if (op[k] == 2) cout << ans[k] << "\n";
    return 0;
}
