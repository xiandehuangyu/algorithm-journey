// n 个数，m 次问：第 l 个到第 r 个里面，出现最多的那个数，出现了几次？内存只有 64 MB
// 对应原库：class172/Code04_ModeCnt1.java、class172/Code04_ModeCnt2.java
// 测试链接：https://www.luogu.com.cn/problem/P5048
//
// 输入：第一行 n、m；第二行 n 个数。n、m 和每个数，都在 1 到 50 万之间；后面 m 行，每行两个数。
//       这两个数，都要先异或上一次的答案，才是真正的 l、r（第一次的时候，上一次的答案是 0）
// 输出：每问一行，出现了几次
// 样例输入：
// 4 1
// 2 3 3 3
// 2 4
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, B = 500, K = N / B + 2;

int n, m;
int a[N];
int p[N];     // 所有的位置。一样的数放在一起，它们的位置从左往右排
int st[N];    // st[v]：v 的位置，在 p 里是从第几个开始放的。放到第 st[v + 1] - 1 个为止
int id[N];    // 第 i 个位置，放在了 p 的第几个
int f[K][K];  // f[x][y]：第 x 块到第 y - 1 块里，最多的那个数，出现了几次
int t[N];

void prepare() {
    for (int i = 0; i < n; i++) st[a[i] + 1]++;
    for (int v = 1; v < N; v++) st[v] += st[v - 1];
    for (int i = 0; i < n; i++) {
        id[i] = st[a[i]] + t[a[i]]++;  // t：这个数，前面已经放了几个
        p[id[i]] = i;
    }
    for (int x = 0; x * B < n; x++) {
        fill(t, t + N, 0);
        int ans = 0;
        for (int i = x * B; i < n; i++) {
            if (i % B == 0) f[x][i / B] = ans;
            ans = max(ans, ++t[a[i]]);
        }
    }
}

int ask(int l, int r) {
    int x = l / B + 1, y = r / B;  // 中间整的块，是第 x 块到第 y - 1 块
    int ans = f[x][y];             // 一块都没有的时候，正好是 0
    // 左边零散的：从它开始往右数，能不能数到 ans + 1 个
    for (int i = l; i <= r && i < x * B; i++)
        while (id[i] + ans < st[a[i] + 1] && p[id[i] + ans] <= r) ans++;
    // 右边零散的：从它开始往左数，能不能数到 ans + 1 个
    for (int i = max(l, y * B); i <= r; i++)
        while (id[i] - ans >= st[a[i]] && p[id[i] - ans] >= l) ans++;
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i];
    prepare();
    int ans = 0;
    while (m--) {
        int l, r;
        cin >> l >> r;
        ans = ask((l ^ ans) - 1, (r ^ ans) - 1);
        cout << ans << "\n";
    }
    return 0;
}
