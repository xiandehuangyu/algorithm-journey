// 有 n 个数，不知道是多少。告诉你 m 段的和，再问 q 段的和是多少，算不出来就打印 UNKNOWN
// 对应原库：class156/Code01_DerivePartialSums.java
// 测试链接：https://www.luogu.com.cn/problem/P8779
//
// 输入：第一行 n、m、q（最大 10^5）
//       后面 m 行，每行 l、r、v：第 l 个数到第 r 个数，加起来是 v（v 可以是负数，不会互相矛盾）
//       后面 q 行，每行 l、r，问第 l 个数到第 r 个数的和
// 输出：每个问题打印一行
// 样例输入：
// 5 3 3
// 1 5 15
// 4 5 9
// 2 3 5
// 1 5
// 1 3
// 1 2
// 样例输出：
// 15
// 6
// UNKNOWN

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;

int fa[N];   // 并查集
ll dist[N];  // 从 i 走到 fa[i]，要走多远。往右走是正的，往左走是负的

int find(int i) {
    if (fa[i] == i) return i;
    int f = fa[i];       // 先记住现在的父亲，下一行 fa[i] 就变了
    fa[i] = find(f);     // 做完这一步，dist[f] 已经是 f 到头的距离
    dist[i] += dist[f];  // i 到头 = i 到 f + f 到头
    return fa[i];
}

// 告诉你：从 l 走到 r，距离是 v
void unite(int l, int r, ll v) {
    int lf = find(l), rf = find(r);
    if (lf == rf) return;  // 本来就能算出来，这句话没有用
    fa[lf] = rf;
    // lf 到 rf = lf 到 l（反着走，是 -dist[l]）+ l 到 r + r 到 rf
    dist[lf] = -dist[l] + v + dist[r];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n + 1; i++) fa[i] = i;  // n 个数，有 n + 1 条线
    while (m--) {
        int l, r;
        ll v;
        cin >> l >> r >> v;
        unite(l, r + 1, v);  // 第 l 个数的左边是 l 号线，第 r 个数的右边是 r + 1 号线
    }
    while (q--) {
        int l, r;
        cin >> l >> r;
        r++;
        if (find(l) != find(r)) cout << "UNKNOWN\n";
        else cout << dist[l] - dist[r] << "\n";  // 上面的 find 已经把两个 dist 都改成到头的距离了
    }
    return 0;
}
