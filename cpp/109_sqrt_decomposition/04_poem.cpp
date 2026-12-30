// n 个数，每个数在 1 到 c 之间。m 次问：第 l 个到第 r 个里面，有几种数，出现的次数是 2、4、6……（不能是 0）
// 对应原库：class172/Code05_Poem1.java、class172/Code05_Poem2.java
// 测试链接：https://www.luogu.com.cn/problem/P4135
//
// 输入：第一行 n、c、m（最大都是 10^5）；第二行 n 个数；后面 m 行，每行两个数 L、R。
//       真正问的是哪一段，要用上一次的答案 ans 来算（第一次的时候，ans 是 0）：
//       l = (L + ans) % n + 1，r = (R + ans) % n + 1，要是 l 比 r 大，就换过来
// 输出：每问一行，有几种数
// 样例输入：
// 5 3 5
// 1 2 2 3 1
// 0 4
// 1 2
// 2 2
// 2 3
// 3 5
// 样例输出：
// 2
// 0
// 0
// 0
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, B = 330, K = N / B + 2;

int n, c, m;
int a[N];
int cnt[K][N];  // cnt[k][v]：前 k 块里，v 有几个
int f[K][K];    // f[x][y]：第 x 块到第 y - 1 块里，有几种数出现了正偶数次。x 等于 y，就是 0
int t[N];       // 临时数一数用的，用完都变回 0

// 一种数，本来有 c 个，再来一个。答案会多几
int change(int c) {
    if (c == 0) return 0;   // 0 个变成 1 个，前后都不算
    return c % 2 ? 1 : -1;  // 奇数变成偶数，多一种；偶数变成奇数，少一种
}

void prepare() {
    int last = (n - 1) / B;  // 最后一块是第几块
    for (int i = 0; i < n; i++) cnt[i / B + 1][a[i]]++;
    for (int k = 1; k <= last; k++)
        for (int v = 1; v <= c; v++) cnt[k][v] += cnt[k - 1][v];
    for (int x = 0; x <= last; x++) {
        int ans = 0;
        for (int i = x * B; i < n; i++) {
            if (i % B == 0) f[x][i / B] = ans;  // 刚好走到第 i / B 块的开头，前面的块都数完了
            ans += change(t[a[i]]++);
        }
        fill(t + 1, t + c + 1, 0);
    }
}

int ask(int l, int r) {
    int x = l / B + 1, y = r / B;  // 中间整的块，是第 x 块到第 y - 1 块
    if (x > y) x = y;              // l 和 r 在同一块，中间一块都没有
    int ans = f[x][y];
    for (int i = l; i <= r; i++) {
        if (i == x * B) i = y * B;  // 走到中间了。那些块已经算过，跳过去
        int v = a[i];
        ans += change(cnt[y][v] - cnt[x][v] + t[v]);  // v 本来有几个：中间的，加上前面零散的
        t[v]++;
    }
    for (int i = l; i <= r; i++) {
        if (i == x * B) i = y * B;
        t[a[i]] = 0;  // 只把用过的变回 0。整个清空要 10 万步，太慢
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> c >> m;
    for (int i = 0; i < n; i++) cin >> a[i];
    prepare();
    int ans = 0;
    while (m--) {
        int l, r;
        cin >> l >> r;
        l = (l + ans) % n;  // 位置从 0 开始，所以不用再加 1
        r = (r + ans) % n;
        if (l > r) swap(l, r);
        ans = ask(l, r);
        cout << ans << "\n";
    }
    return 0;
}
