// 空中有 n 个靶子，每个是一个长方形，立在 z 那么远的地方，远近都不一样
// 依次打 m 发子弹，从 (x, y) 一直往前飞，碰到第一个靶子（边上也算），靶子倒下，子弹也停了。每一发打中了谁？
// 反过来想：从近到远看靶子，每个靶子，是被能打到它的子弹里，最早的那一发打倒的
// 对应原库：class206/Code01_ShootingGallery1.java、class206/Code01_ShootingGallery2.java
// 测试链接：https://www.luogu.com.cn/problem/CF44G
//
// 输入：第一行 n（最大 10^5）；后面 n 行，每行 l r d u z，靶子横着是 l 到 r，竖着是 d 到 u；
//       再一行 m（最大 10^5）；后面 m 行，每行一发子弹 x y。都在 0 到 10^7 之间
// 输出：m 行，每一发打中了几号靶子，没有打中是 0
// 样例输入：
// 2
// 1 4 1 4 1
// 2 5 2 6 2
// 4
// 0 0
// 3 3
// 4 5
// 3 5
// 样例输出：
// 0
// 1
// 2
// 0

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, INF = 1e9;

struct Target {
    int l, r, d, u, z, id;
} t[N];

int n, m;
int x[N][2];  // 第 i 发子弹
int ls[N], rs[N], fa[N];
int lo[N][2], hi[N][2];
bool used[N];  // 第 i 发子弹，已经打中过了
int mn[N];     // i 这一片里，还没有用掉的，最早是第几发。没有就是 INF
int a[N];
int L[2], R[2], ans;  // 现在的靶子，和现在找到的最早是第几发
int hit[N];

void up(int i) {
    mn[i] = min(used[i] ? INF : i, min(mn[ls[i]], mn[rs[i]]));
}

int build(int l, int r, int d) {
    if (l > r) return 0;
    int mid = (l + r) / 2;
    nth_element(a + l, a + mid, a + r + 1, [d](int i, int j) { return x[i][d] < x[j][d]; });
    int i = a[mid];
    ls[i] = build(l, mid - 1, !d);
    rs[i] = build(mid + 1, r, !d);
    fa[ls[i]] = fa[rs[i]] = i;  // 删的时候，要从下往上走
    for (int k = 0; k < 2; k++) {
        lo[i][k] = min(x[i][k], min(lo[ls[i]][k], lo[rs[i]][k]));
        hi[i][k] = max(x[i][k], max(hi[ls[i]][k], hi[rs[i]][k]));
    }
    up(i);
    return i;
}

// 第 i 发子弹用掉了。框不用缩小：大一点，只是少省掉几步，不会错
void erase(int i) {
    used[i] = true;
    for (; i; i = fa[i]) up(i);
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

// 在 i 这一片里，找能打到这个靶子的，最早的一发
void ask(int i) {
    if (mn[i] >= ans) return;  // 这一片最早的，也不比手里的早。全都用掉了，也是在这里回去
    int c = cover(i);
    if (c == 0) return;
    if (c == 2) {
        ans = mn[i];
        return;
    }
    if (!used[i] && in(i)) ans = min(ans, i);
    int l = ls[i], r = rs[i];
    if (mn[l] > mn[r]) swap(l, r);  // 先去可能更早的一边
    ask(l);
    ask(r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> t[i].l >> t[i].r >> t[i].d >> t[i].u >> t[i].z;
        t[i].id = i;
    }
    cin >> m;
    for (int i = 1; i <= m; i++) {
        cin >> x[i][0] >> x[i][1];
        a[i] = i;
    }
    for (int d = 0; d < 2; d++) lo[0][d] = INF, hi[0][d] = -INF;
    mn[0] = INF;
    int root = build(1, m, 0);
    sort(t + 1, t + n + 1, [](const Target& p, const Target& q) { return p.z < q.z; });
    for (int i = 1; i <= n; i++) {
        L[0] = t[i].l, R[0] = t[i].r, L[1] = t[i].d, R[1] = t[i].u;
        ans = INF;
        ask(root);
        if (ans == INF) continue;  // 没有子弹打得到它
        hit[ans] = t[i].id;
        erase(ans);
    }
    for (int i = 1; i <= m; i++) cout << hit[i] << "\n";
    return 0;
}
