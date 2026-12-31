// n 个数，问 m 次：第 l 个到第 r 个里，有几对逆序对（前面的数，比后面的大）
// 对应原库：class178/Code02_OfflineInversion1.java、class178/Code02_OfflineInversion2.java
// 测试链接：https://www.luogu.com.cn/problem/P5047
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数（0 到 10^9）；后面 m 行，每行 l、r
// 输出：每问一行，有几对
// 样例输入：
// 4 1
// 1 4 2 3
// 2 4
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, K = 320;  // K：给数分块，一块有几个

int n, m, B;
int a[N];
struct Ask {
    int l, r, id;
} q[N];
struct Note {  // left：是不是左头走的时候记的。左头和右头，要问的不一样
    int s, e, i, sgn;
    bool left;
};
vector<Note> note[N];
int one[N + K], blk[N / K + 2];  // 两个加起来，就是已经放好的数里，不超过 v 的有几个
long long R[N], L[N], d[N], ans[N];
int l = 1, r = 0;

// 放进来一个 v：不超过 v 的、不超过 v + 1 的……个数全都加 1。零散的一个一个加，整块的只记一笔
void add(int v) {
    int b = v / K;
    for (int i = v; i < (b + 1) * K; i++) one[i]++;
    for (int i = b + 1; i <= n / K; i++) blk[i]++;
}

// 已经放好的数里，不超过 v 的有几个。只看两个数，和树状数组比，放得慢，问得快
int le(int v) { return one[v] + blk[v / K]; }

void moveL(int x, int i) {
    if (x < l) note[r].push_back({x, l - 1, i, 1, true});
    else note[r].push_back({l, x - 1, i, -1, true});
    l = x;
}

void moveR(int y, int i) {
    if (y > r) note[l - 1].push_back({r + 1, y, i, -1, false});
    else note[l - 1].push_back({y + 1, r, i, 1, false});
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
    cin >> n >> m;
    vector<int> all;
    for (int i = 1; i <= n; i++) cin >> a[i], all.push_back(a[i]);
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    // 换成第几小，从 1 开始，最大不超过 n
    for (int i = 1; i <= n; i++) a[i] = lower_bound(all.begin(), all.end(), a[i]) - all.begin() + 1;
    for (int i = 0; i < m; i++) cin >> q[i].l >> q[i].r, q[i].id = i;
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);
    for (int i = 0; i < m; i++) {
        auto [x, y, id] = q[i];
        if (l > x) moveL(x, i);
        if (r < y) moveR(y, i);
        if (l < x) moveL(x, i);
        if (r > y) moveR(y, i);
    }
    // 第二次离线：一个一个放。放好第 i 个，就把 note[i] 里的账都算掉。note[0] 里的一定是 0，不用算
    for (int i = 1; i <= n; i++) {
        R[i] = R[i - 1] + (i - 1 - le(a[i]));  // 从右边进来的，看前面有几个比它大
        add(a[i]);
        L[i] = L[i - 1] + le(a[i] - 1);  // 从左边进来的，看里面有几个比它小
        for (auto [s, e, id, sgn, left] : note[i]) {
            long long sum = 0;
            if (left)
                for (int j = s; j <= e; j++) sum += le(a[j] - 1);
            else
                for (int j = s; j <= e; j++) sum += i - le(a[j]);
            d[id] += sgn * sum;
        }
    }
    long long now = 0;
    for (int i = 0; i < m; i++) {
        auto [x, y, id] = q[i];
        now += d[i];
        ans[id] = now + R[y] + L[x - 1];
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
