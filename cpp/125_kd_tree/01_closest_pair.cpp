// 平面上有 n 个点，离得最近的两个点，隔多远？
// 用 K-D 树：每个点都去问一次，除了我自己，离我最近的有多远
// 对应原库：class205/Code01_ClosestPair1.java、class205/Code01_ClosestPair2.java
// 测试链接：https://www.luogu.com.cn/problem/P1429
//
// 输入：第一行 n（2 到 200000）；后面 n 行，每行一个点的坐标 x y（0 到 10^9）
// 输出：一行，最近的两个点隔多远，保留 4 位小数
// 样例输入：
// 3
// 1 1
// 1 2
// 2 2
// 样例输出：
// 1.0000

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
const long long INF = 4e18;

int n;
long long x[N][2];             // 第 i 个点：x[i][0] 是横坐标，x[i][1] 是纵坐标
int ls[N], rs[N];              // i 这一片，又分成左右两小片，是以谁为头的，0 表示没有
long long lo[N][2], hi[N][2];  // 框住 i 这一片的框：第 d 维，最小是 lo[i][d]，最大是 hi[i][d]
int a[N];                      // 建树的时候，把点的编号换来换去
long long ans = INF;           // 最近的有多远。先不开方，省得有误差

// 框住 i 自己，和左右两小片
void up(int i) {
    for (int d = 0; d < 2; d++) {
        lo[i][d] = min(x[i][d], min(lo[ls[i]][d], lo[rs[i]][d]));
        hi[i][d] = max(x[i][d], max(hi[ls[i]][d], hi[rs[i]][d]));
    }
}

// a[l]～a[r] 这些点，分成一片，返回谁是头。这一层按第 d 维分，下一层换一维
int build(int l, int r, int d) {
    if (l > r) return 0;
    int mid = (l + r) / 2;
    // 不用排好，只要最中间的站对地方：它左边的都不比它大，右边的都不比它小
    nth_element(a + l, a + mid, a + r + 1, [d](int i, int j) { return x[i][d] < x[j][d]; });
    int i = a[mid];
    ls[i] = build(l, mid - 1, !d);
    rs[i] = build(mid + 1, r, !d);
    up(i);
    return i;
}

long long dist(int i, int j) {
    long long dx = x[i][0] - x[j][0], dy = x[i][1] - x[j][1];
    return dx * dx + dy * dy;
}

// 点 p 到 i 这一片，再近也有这么远：就是到框的距离。p 在框里面，就是 0
long long atLeast(int p, int i) {
    if (!i) return INF;
    long long s = 0;
    for (int d = 0; d < 2; d++) {
        long long t = max({lo[i][d] - x[p][d], x[p][d] - hi[i][d], 0LL});
        s += t * t;
    }
    return s;
}

// 在 i 这一片里，找离 p 最近的
void ask(int p, int i) {
    if (i != p) ans = min(ans, dist(p, i));  // 不能和自己比
    int l = ls[i], r = rs[i];
    long long dl = atLeast(p, l), dr = atLeast(p, r);
    if (dl > dr) swap(l, r), swap(dl, dr);  // 先去近的：ans 早点变小，另一边就可能不用去了
    if (dl < ans) ask(p, l);
    if (dr < ans) ask(p, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> x[i][0] >> x[i][1];
        a[i] = i;
    }
    for (int d = 0; d < 2; d++) lo[0][d] = INF, hi[0][d] = -INF;  // 空的一片，取最小、最大都不算数
    int root = build(1, n, 0);
    for (int i = 1; i <= n; i++) ask(i, root);
    cout << fixed << setprecision(4) << sqrt((double)ans) << "\n";
    return 0;
}
