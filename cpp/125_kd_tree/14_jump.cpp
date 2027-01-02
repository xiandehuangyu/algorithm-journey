// 有 n 座城市，第 i 座在 (x, y)。有 m 个弹跳装置，每个在 p 号城市，花 t 的时间，能跳到一个长方形里的随便哪一座城市
// 装置可以用很多次。从 1 号出发，到别的每一座城市，最少要多久？保证都能到
// 优化建图：城市分成 K-D 树，每一片也当成一个点。从一片，走到它的头、左右两小片，都不花时间
// 对应原库：class206/Code05_Jump1.java、class206/Code05_Jump2.java
// 测试链接：https://www.luogu.com.cn/problem/P5471
//
// 输入：第一行 n m w h（n 最大 70000，m 最大 150000，坐标在 1 到 w、1 到 h 之间，w、h 不超过 n）；
//       后面 n 行，每行 x y；后面 m 行，每行 p t l r d u，长方形横着是 l 到 r，竖着是 d 到 u（t 最大 10000）
// 输出：n-1 行，到 2、3……n 号城市，最少要多久
// 样例输入：
// 5 3 5 5
// 1 1
// 3 1
// 4 1
// 2 2
// 3 3
// 1 123 1 5 1 5
// 1 50 1 5 1 1
// 3 10 2 2 2 2
// 样例输出：
// 50
// 50
// 60
// 123

#include <bits/stdc++.h>
using namespace std;

const int N = 70005, INF = 1e9;

struct Jump {
    int t, l, r, d, u;
};

int n, m;
int x[N][2];
int ls[N], rs[N];
int lo[N][2], hi[N][2];
int a[N];
vector<Jump> g[N];  // 每座城市里的装置
int dis[N * 2];     // 1～n 是城市，n + i 是以 i 为头的那一片
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;
int L[2], R[2];

int build(int l, int r, int d) {
    if (l > r) return 0;
    int mid = (l + r) / 2;
    nth_element(a + l, a + mid, a + r + 1, [d](int i, int j) { return x[i][d] < x[j][d]; });
    int i = a[mid];
    ls[i] = build(l, mid - 1, !d);
    rs[i] = build(mid + 1, r, !d);
    for (int k = 0; k < 2; k++) {
        lo[i][k] = min(x[i][k], min(lo[ls[i]][k], lo[rs[i]][k]));
        hi[i][k] = max(x[i][k], max(hi[ls[i]][k], hi[rs[i]][k]));
    }
    return i;
}

int cover(int i) {
    int s = 2;
    for (int d = 0; d < 2; d++) {
        if (hi[i][d] < L[d] || R[d] < lo[i][d]) return 0;
        if (lo[i][d] < L[d] || R[d] < hi[i][d]) s = 1;
    }
    return s;
}

bool in(int i) {
    return L[0] <= x[i][0] && x[i][0] <= R[0] && L[1] <= x[i][1] && x[i][1] <= R[1];
}

// 花 v 能到 u，比以前快，就记下来
void relax(int u, int v) {
    if (v < dis[u]) {
        dis[u] = v;
        q.push({v, u});
    }
}

// 花 v，能到长方形里的每一座城市。整片都在里面的，只要到那一片就行
void jump(int i, int v) {
    if (!i || dis[n + i] <= v) return;  // 这一片，早就能更快地到了
    int c = cover(i);
    if (c == 0) return;
    if (c == 2) {
        relax(n + i, v);
        return;
    }
    if (in(i)) relax(i, v);
    jump(ls[i], v);
    jump(rs[i], v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int w, h;
    cin >> n >> m >> w >> h;
    for (int i = 1; i <= n; i++) {
        cin >> x[i][0] >> x[i][1];
        a[i] = i;
    }
    while (m--) {
        int p;
        Jump j;
        cin >> p >> j.t >> j.l >> j.r >> j.d >> j.u;
        g[p].push_back(j);
    }
    for (int d = 0; d < 2; d++) lo[0][d] = INF, hi[0][d] = -INF;
    int root = build(1, n, 0);
    fill(dis, dis + 2 * n + 1, INF);
    relax(1, 0);
    while (!q.empty()) {
        auto [v, u] = q.top();
        q.pop();
        if (v > dis[u]) continue;
        if (u > n) {  // 到了一整片：里面的每一座城市都能到，不花时间
            int i = u - n;
            relax(i, v);
            if (ls[i]) relax(n + ls[i], v);
            if (rs[i]) relax(n + rs[i], v);
        } else {
            for (Jump& j : g[u]) {  // 装置的边不用存，走到了，再现找
                L[0] = j.l, R[0] = j.r, L[1] = j.d, R[1] = j.u;
                jump(root, v + j.t);
            }
        }
    }
    for (int i = 2; i <= n; i++) cout << dis[i] << "\n";
    return 0;
}
