// n 棵蒲公英，每一棵是一个种类。m 次问：第 l 棵到第 r 棵里面，哪种最多？一样多的，要编号最小的那种
// 对应原库：class172/Code03_Violet1.java、class172/Code03_Violet2.java
// 测试链接：https://www.luogu.com.cn/problem/P4168
//
// 输入：第一行 n（最大 40000）、m（最大 50000）；第二行 n 个种类的编号（1 到 10^9）；后面 m 行，每行两个数 L、R。
//       真正问的是哪一段，要用上一次的答案 x 来算（第一次的时候，x 是 0）：
//       l = (L + x - 1) % n + 1，r = (R + x - 1) % n + 1，要是 l 比 r 大，就换过来
// 输出：每问一行，种类的编号
// 样例输入：
// 6 3
// 1 2 3 2 1 2
// 1 5
// 3 6
// 1 5
// 样例输出：
// 1
// 2
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 40005, B = 200, K = N / B + 2;

int n, m;
int a[N];
vector<int> all;  // 所有的种类，从小到大。编号很大，换成"第几小的"来用
int cnt[K][N];    // cnt[k][v]：前 k 块里，v 有几个
int f[K][K];      // f[x][y]：第 x 块到第 y - 1 块里，最多的是哪一种
int t[N];         // 临时数一数用的，用完都变回 0

void prepare() {
    int last = (n - 1) / B, kinds = all.size();
    for (int i = 0; i < n; i++) cnt[i / B + 1][a[i]]++;
    for (int k = 1; k <= last; k++)
        for (int v = 0; v < kinds; v++) cnt[k][v] += cnt[k - 1][v];
    for (int x = 0; x <= last; x++) {
        int ans = 0;  // 现在最多的是谁
        for (int i = x * B; i < n; i++) {
            if (i % B == 0) f[x][i / B] = ans;
            int v = a[i];
            t[v]++;
            if (t[v] > t[ans] || (t[v] == t[ans] && v < ans)) ans = v;
        }
        fill(t, t + kinds, 0);
    }
}

int ask(int l, int r) {
    int x = l / B + 1, y = r / B;                         // 中间整的块，是第 x 块到第 y - 1 块
    if (x > y) x = y;                                     // 在同一块，中间一块都没有
    int ans = f[x][y], best = cnt[y][ans] - cnt[x][ans];  // 先看中间的整块里，谁最多，有几个
    for (int i = l; i <= r; i++) {
        if (i == x * B) i = y * B;
        int v = a[i], c = cnt[y][v] - cnt[x][v] + ++t[v];  // 到现在为止，v 有几个
        if (c > best || (c == best && v < ans)) best = c, ans = v;
    }
    for (int i = l; i <= r; i++) {
        if (i == x * B) i = y * B;
        t[a[i]] = 0;
    }
    return all[ans];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i], all.push_back(a[i]);
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    for (int i = 0; i < n; i++) a[i] = lower_bound(all.begin(), all.end(), a[i]) - all.begin();
    prepare();
    int ans = 0;
    while (m--) {
        int l, r;
        cin >> l >> r;
        l = (l + ans - 1) % n;  // 位置从 0 开始，所以不用再加 1
        r = (r + ans - 1) % n;
        if (l > r) swap(l, r);
        ans = ask(l, r);
        cout << ans << "\n";
    }
    return 0;
}
