// 平面上有 n 个点。问 m 次：离 (px, py) 第 k 远的点，是几号？一样远的，编号小的算更远
// 对应原库：class205/Code02_QueryKthFarthest1.java、class205/Code02_QueryKthFarthest2.java
// 测试链接：https://www.luogu.com.cn/problem/P2093
//
// 输入：第一行 n（最大 10^5）；后面 n 行，每行一个点的坐标 x y；再一行 m（最大 10^4）；
//       后面 m 行，每行 px py k（k 最大 20）。坐标都在 -10^9 到 10^9 之间
// 输出：m 行，每行一个编号
// 样例输入：
// 3
// 0 0
// 0 1
// 0 2
// 3
// 1 1 2
// 0 0 3
// 0 1 1
// 样例输出：
// 3
// 1
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
const long long INF = 4e18;

int n, m;
long long x[N][2];
int ls[N], rs[N];
long long lo[N][2], hi[N][2];
int a[N];

typedef pair<long long, int> Far;                     // (多远, -编号)：越大，排得越靠前。一样远的，编号小的靠前
long long p[2];                                       // 现在问的点
priority_queue<Far, vector<Far>, greater<Far>> best;  // 手里最远的 k 个，最上面的是里面最近的

void up(int i) {
    for (int d = 0; d < 2; d++) {
        lo[i][d] = min(x[i][d], min(lo[ls[i]][d], lo[rs[i]][d]));
        hi[i][d] = max(x[i][d], max(hi[ls[i]][d], hi[rs[i]][d]));
    }
}

int build(int l, int r, int d) {
    if (l > r) return 0;
    int mid = (l + r) / 2;
    nth_element(a + l, a + mid, a + r + 1, [d](int i, int j) { return x[i][d] < x[j][d]; });
    int i = a[mid];
    ls[i] = build(l, mid - 1, !d);
    rs[i] = build(mid + 1, r, !d);
    up(i);
    return i;
}

// p 到 i 这一片，再远也只有这么远：就是到框的四个角里，最远的那个
long long atMost(int i) {
    if (!i) return -1;
    long long s = 0;
    for (int d = 0; d < 2; d++) {
        long long t = max(abs(p[d] - lo[i][d]), abs(p[d] - hi[i][d]));
        s += t * t;
    }
    return s;
}

// 在 i 这一片里，找更远的，换进手里
void ask(int i) {
    if (!i) return;
    long long dx = p[0] - x[i][0], dy = p[1] - x[i][1];
    Far me(dx * dx + dy * dy, -i);
    if (me > best.top()) best.pop(), best.push(me);
    int l = ls[i], r = rs[i];
    long long dl = atMost(l), dr = atMost(r);
    if (dl < dr) swap(l, r), swap(dl, dr);  // 先去可能更远的一边
    // 一样远也要去看：里面可能有编号更小的
    if (dl >= best.top().first) ask(l);
    if (dr >= best.top().first) ask(r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> x[i][0] >> x[i][1];
        a[i] = i;
    }
    for (int d = 0; d < 2; d++) lo[0][d] = INF, hi[0][d] = -INF;
    int root = build(1, n, 0);
    cin >> m;
    while (m--) {
        int k;
        cin >> p[0] >> p[1] >> k;
        best = {};
        while (k--) best.push({-1, 0});  // 先放 k 个假的，谁来都比它远。这样就不用管够不够 k 个了
        ask(root);
        cout << -best.top().second << "\n";
    }
    return 0;
}
