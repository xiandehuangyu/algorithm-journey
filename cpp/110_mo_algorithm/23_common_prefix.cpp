// 一个字符串，一个 k。问 m 次：在第 l 个到第 r 个位置里，挑两个位置，各从那里开始往后看，
// 前 k 个字符一模一样的，有几对。后面不够 k 个字符的位置，和谁都配不上
// 对应原库：class179/Code03_LCP1.java、class179/Code03_LCP2.java
// 测试链接：https://www.luogu.com.cn/problem/P5112
//
// 输入：第一行 n、m、k；第二行一个长 n 的字符串，只有 f、z、o、u、t、s、y 这 7 种字母；后面 m 行，每行 l、r。
//       n 最大 300 万，m 最大 10^5，n * n * m 不超过 10^15
// 输出：每问一行，有几对
// 样例输入：
// 20 5 3
// oouuoouuoouuoouuoouu
// 10 16
// 2 15
// 6 7
// 1 19
// 15 18
// 样例输出：
// 3
// 18
// 0
// 32
// 0

#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
const int N = 3000005, M = 100005;
const ull P = (1ULL << 61) - 1;

int n, m, k, B;
string s;
pair<ull, int> h[N];  // 每个位置往后 k 个字符的哈希值，和它是第几个位置
int a[N];             // 每个位置往后 k 个字符，是几号。一模一样的，号码才一样
struct Ask {
    int l, r, id;
} q[M];
int cnt[N];
long long num, ans[M];

ull mul(ull x, ull y) {
    __int128 z = (__int128)x * y;
    ull w = (ull)(z >> 61) + (ull)(z & P);
    return w >= P ? w - P : w;
}

void add(int x) { num += cnt[x]++; }
void del(int x) { num -= --cnt[x]; }

bool before(const Ask& x, const Ask& y) {
    int p = x.l / B, t = y.l / B;
    if (p != t) return p < t;
    return p % 2 ? x.r > y.r : x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k >> s;
    int len = n - k + 1;  // 只有前 len 个位置，后面够 k 个字符
    ull b = mt19937_64(chrono::steady_clock::now().time_since_epoch().count())() % (P - 1000) + 500;
    ull w = 1, x = 0;  // w：b 的 k 次方；x：现在这 k 个字符的哈希值
    for (int i = 1; i <= n; i++) {
        x = (mul(x, b) + s[i - 1]) % P;
        if (i <= k) w = mul(w, b);
        else x = (x + P - mul(w, s[i - k - 1])) % P;  // 右边进来一个，左边就出去一个
        if (i >= k) h[i - k + 1] = {x, i - k + 1};
    }
    sort(h + 1, h + len + 1);
    for (int i = 1, c = 0; i <= len; i++) {
        if (i == 1 || h[i].first != h[i - 1].first) c++;
        a[h[i].second] = c;
    }
    int c = 0;
    for (int i = 0; i < m; i++) {
        int l, r;
        cin >> l >> r;
        r = min(r, len);
        if (l <= r) q[c++] = {l, r, i};  // 一个能用的位置都没有的，答案就是 0，不用做
    }
    B = max(1, int(n / sqrt(m)));
    sort(q, q + c, before);
    int l = 1, r = 0;
    for (int i = 0; i < c; i++) {
        auto [u, v, id] = q[i];
        while (l > u) add(a[--l]);
        while (r < v) add(a[++r]);
        while (l < u) del(a[l++]);
        while (r > v) del(a[r--]);
        ans[id] = num;
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
