// n 个数，一个 k。问 m 次：第 l 个到第 r 个里，有几段连着的数，异或起来正好是 k
// 对应原库：class176/Code05_XorSequence1.java、class176/Code05_XorSequence2.java
// 测试链接：https://www.luogu.com.cn/problem/P4462
//
// 输入：第一行 n、m、k；第二行 n 个数；后面 m 行，每行 l、r。n 和 m 最大 10^5，k 和每个数都在 0 到 10^5 之间
// 输出：每问一行，有几段
// 样例输入：
// 4 5 1
// 1 2 3 1
// 1 4
// 1 3
// 2 3
// 2 4
// 4 4
// 样例输出：
// 4
// 2
// 1
// 2
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, V = 1 << 17;  // 不超过 10^5 的数，怎么异或，都比 2^17 小

int n, m, k, B;
int s[N];  // s[i]：前 i 个数，异或起来是几
struct Ask {
    int l, r, id;
} q[N];
int cnt[V];
long long num, ans[N];  // 有几段。最多有 50 亿段，int 放不下

// 和自己异或起来是 k 的，是 x ^ k。先数，再把自己放进去：k 是 0 的时候，不能把自己也数上
void add(int x) {
    num += cnt[x ^ k];
    cnt[x]++;
}

void del(int x) {
    cnt[x]--;
    num -= cnt[x ^ k];
}

bool before(const Ask& x, const Ask& y) {
    int p = x.l / B, t = y.l / B;
    if (p != t) return p < t;
    return p % 2 ? x.r > y.r : x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k;
    for (int i = 1; i <= n; i++) {
        cin >> s[i];
        s[i] ^= s[i - 1];
    }
    for (int i = 0; i < m; i++) {
        cin >> q[i].l >> q[i].r;
        q[i].l--;  // 第 l 个到第 r 个，要用到 s[l - 1] 到 s[r]
        q[i].id = i;
    }
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);
    int l = 0, r = -1;  // 位置从 0 开始，空的窗口也从 0 开始
    for (int i = 0; i < m; i++) {
        auto [x, y, id] = q[i];
        while (l > x) add(s[--l]);
        while (r < y) add(s[++r]);
        while (l < x) del(s[l++]);
        while (r > y) del(s[r--]);
        ans[id] = num;
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
