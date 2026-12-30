// n 个数，一开始是第 0 秒。后面每一秒做一件事：第 l 个到第 r 个数，都加上 x（可以是负的）；
// 或者问：第 p 个数，在这之前的那些秒里，有几秒不小于 y
// 对应原库：class173/Code02_Sequence1.java、class173/Code02_Sequence2.java
// 测试链接：https://www.luogu.com.cn/problem/P3863
//
// 输入：第一行 n、q（最大都是 10^5）；第二行 n 个数；后面 q 行，第 i 行是第 i 秒做的事：
//       1 l r x：第 l 个到第 r 个数，都加上 x
//       2 p y：问第 0 秒到第 i - 1 秒里，有几秒，第 p 个数不小于 y
//       数、x、y 都在 -10^9 到 10^9 之间
// 输出：每问一行，有几秒
// 样例输入：
// 3 3
// 1 3 5
// 2 1 2
// 1 1 2 -3
// 2 1 1
// 样例输出：
// 0
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, B = 200;

int n, q;
int a[N];
vector<pair<int, int>> chg[N];  // chg[p]：从第 p 个数开始，{从第几秒起, 多加几}
vector<pair<int, int>> que[N];  // que[p]：问第 p 个数的，{第几秒问的, y}
long long d[N];                 // d[t]：现在看的这个数，第 t 秒的时候，一共加了几
long long s[N], tag[N / B + 1];
int ans[N];

void build(int k) {
    int l = k * B, r = min(q + 1, l + B);
    copy(d + l, d + r, s + l);
    sort(s + l, s + r);
}

// 从第 t 秒开始，一直到最后，都多加 x
void add(int t, int x) {
    int k = t / B;
    for (; t < min(q + 1, (k + 1) * B); t++) d[t] += x;
    build(k);
    for (k++; k * B <= q; k++) tag[k] += x;  // 后面的块全都是整块，最后一块不满也没关系
}

// 第 0 秒到第 t - 1 秒，有几秒加的数不小于 c
int ask(int t, long long c) {
    int res = 0, k = 0;
    for (; (k + 1) * B <= t; k++)
        res += s + (k + 1) * B - lower_bound(s + k * B, s + (k + 1) * B, c - tag[k]);
    for (int i = k * B; i < t; i++) res += d[i] + tag[k] >= c;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> a[i];
    memset(ans, -1, sizeof ans);  // -1：这一秒不是问
    for (int t = 1; t <= q; t++) {
        int op, l, r, x;
        cin >> op;
        if (op == 1) {
            cin >> l >> r >> x;
            chg[l].push_back({t, x});
            chg[r + 1].push_back({t, -x});  // 从第 r + 1 个数开始，就没有加了，减回去
        } else {
            cin >> l >> x;
            que[l].push_back({t, x});
        }
    }
    for (int p = 1; p <= n; p++) {  // 一个数一个数地看，手里一直是这个数每一秒的样子
        for (auto [t, x] : chg[p]) add(t, x);
        for (auto [t, y] : que[p]) ans[t] = ask(t, (long long)y - a[p]);
    }
    for (int t = 1; t <= q; t++)
        if (ans[t] >= 0) cout << ans[t] << "\n";
    return 0;
}
