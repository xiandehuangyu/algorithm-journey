// n 个数，一个 k。问 m 次：第 l 个到第 r 个里，有几对数（位置不一样），异或起来的二进制里，正好有 k 个 1
// 对应原库：class178/Code01_MoOfflineTwice1.java、class178/Code01_MoOfflineTwice2.java
// 测试链接：https://www.luogu.com.cn/problem/P4887
//
// 输入：第一行 n、m、k；第二行 n 个数；后面 m 行，每行 l、r。n 和 m 最大 10^5，k 和每个数都比 2^14 小
// 输出：每问一行，有几对
// 样例输入：
// 5 5 2
// 3 4 8 0 2
// 4 5
// 3 5
// 1 4
// 2 5
// 1 5
// 样例输出：
// 0
// 1
// 2
// 3
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, V = 1 << 14;

int n, m, k, B;
int a[N];
struct Ask {
    int l, r, id;
} q[N];
struct Note {  // 一笔账：第 s 个数到第 e 个数，每个都问一遍，全加起来，再乘 sgn，算给第 i 个做的问
    int s, e, i, sgn;
};
vector<Note> note[N];  // note[x]：前 x 个数都放好的时候，要算哪几笔账
vector<int> mask;      // 二进制里正好有 k 个 1 的数
int cnt[V];            // cnt[v]：已经放好的数里，有几个能和 v 配成一对
long long R[N];        // R[i]：第 1 个到第 i 个数，每个都数一数，自己前面有几个能配，全加起来
long long L[N];        // L[i]：同上，只是连自己也一起数。只有 k 是 0 的时候，才和 R 不一样
long long d[N], ans[N];
int l = 1, r = 0;  // 窗口

// 左头走到 x。放进来的，要问"前 r 个里有几个能配"，先记账
void moveL(int x, int i) {
    if (x < l) note[r].push_back({x, l - 1, i, 1});
    else note[r].push_back({l, x - 1, i, -1});  // 拿出去的，加变成减
    l = x;
}

// 右头走到 y。放进来的，要减掉"前 l - 1 个里有几个能配"，先记账
void moveR(int y, int i) {
    if (y > r) note[l - 1].push_back({r + 1, y, i, -1});
    else note[l - 1].push_back({y + 1, r, i, 1});
    r = y;
}

bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    return s % 2 ? x.r > y.r : x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) cin >> q[i].l >> q[i].r, q[i].id = i;
    for (int v = 0; v < V; v++)
        if (__builtin_popcount(v) == k) mask.push_back(v);
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);  // 第一次离线：换一个先后
    for (int i = 0; i < m; i++) {
        auto [x, y, id] = q[i];
        if (l > x) moveL(x, i);
        if (r < y) moveR(y, i);
        if (l < x) moveL(x, i);
        if (r > y) moveR(y, i);
    }
    // 第二次离线：从前往后，一个一个放。放一个很慢，要走几千步，可是一共只放 n 个。
    // 放好第 i 个，就把 note[i] 里的账都算掉。前 0 个里什么都没有，note[0] 里的一定是 0，不用算
    for (int i = 1; i <= n; i++) {
        R[i] = R[i - 1] + cnt[a[i]];
        for (int x : mask) cnt[a[i] ^ x]++;
        L[i] = L[i - 1] + cnt[a[i]];
        for (auto [s, e, id, sgn] : note[i]) {
            long long sum = 0;
            for (int j = s; j <= e; j++) sum += cnt[a[j]];  // 问一个，只要看一眼
            d[id] += sgn * sum;
        }
    }
    long long now = 0;
    for (int i = 0; i < m; i++) {
        auto [x, y, id] = q[i];
        now += d[i];  // 每笔账都是"比上一问多几对"，所以照着做的先后，一路加过来
        ans[id] = now + R[y] + L[x - 1];
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
