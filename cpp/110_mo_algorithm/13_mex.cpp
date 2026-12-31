// n 个数，问 m 次：第 l 个到第 r 个里，没有出现的、最小的自然数是几（从 0 开始）
// 对应原库：class177/Code05_MoDelUndo1.java、class177/Code05_MoDelUndo2.java
// 测试链接：https://www.luogu.com.cn/problem/P4137
//
// 输入：第一行 n、m（最大都是 20 万）；第二行 n 个数（0 到 20 万）；后面 m 行，每行 l、r
// 输出：每问一行，没有出现的、最小的数
// 样例输入：
// 5 5
// 2 1 0 2 1
// 3 3
// 2 3
// 2 4
// 1 2
// 3 5
// 样例输出：
// 1
// 2
// 3
// 0
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int n, m, B;
int a[N];
struct Ask {
    int l, r, id;
} q[N];
int cnt[N], mex;  // mex：没有出现的、最小的数
int ans[N];

void del(int x) {
    if (--cnt[x] == 0) mex = min(mex, x);  // x 没有了，它要是更小，就换成它
}

// 这一次，右头要从大到小：右头只许往左走
bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    return x.r > y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i], cnt[a[i]]++;
    while (cnt[mex] > 0) mex++;  // 一开始，n 个数全都在窗口里
    for (int i = 0; i < m; i++) cin >> q[i].l >> q[i].r, q[i].id = i;
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);
    int l = 1;
    for (int i = 0; i < m;) {
        int k = q[i].l / B, s = max(1, k * B);  // 左头都在第 k 块。这一块第一个位置是 s
        while (l < s) del(a[l++]);              // s 左边的，以后再也用不上了，拿走就不放回来
        int whole = mex, r = n;
        for (; i < m && q[i].l / B == k; i++) {
            auto [x, y, id] = q[i];
            while (r > y) del(a[r--]);
            int old = mex;
            for (int j = s; j < x; j++) del(a[j]);  // 从 s 到 x - 1，临时拿走，问完就放回来
            ans[id] = mex;
            for (int j = x - 1; j >= s; j--) cnt[a[j]]++;
            mex = old;
        }
        while (r < n) cnt[a[++r]]++;  // 做完一块，右边的全都放回来，给下一块用
        mex = whole;
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
