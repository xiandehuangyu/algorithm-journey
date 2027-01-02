// 空间里有 n 个摄像头，每个有坐标 (x, y, z)。再做 m 次操作
// 0 i x y z：第 i 个摄像头，搬到 (x, y, z)
// 1 x y z r：球心在 (x, y, z)、半径是 r 的球面上，正好有一个摄像头，它是第几个？在球里面的不算
// 操作里除了种类，每个数都加密了：真的数是 t，给出来的是 f(last * t + 1)，其中 f(s) = A * s - B * sin(s)，
// last 是上一次 1 操作的答案，一开始是 0.1
// 对应原库：class206/Code02_CameraRelocationAndQueries1.java、class206/Code02_CameraRelocationAndQueries2.java
// 测试链接：https://www.luogu.com.cn/problem/P11716
//
// 输入：第一行 n m（最大 65536）；第二行 A B（0 <= B < A < 5）；后面 n 行，每行 x y z；后面 m 行，每行一个操作。
//       坐标都在 -100 到 100 之间
// 输出：每个 1 操作，打印一行答案
// 样例输入：
// 6 10
// 1 0
// -3.6 7.2 3.6
// 9.7 0.4 0.5
// 8.8 -4.7 0.5
// 9.6 8.2 -5.7
// 0.3 -9.9 1.5
// 0.5 -5.7 -1.0
// 0 1.3 1.92 0.13 1.85
// 1 1.98 1.55 1.2 2.360183811
// 1 8.2 0.9 2.1 9.981091248
// 1 -7.4 -44.0 11.2 83.061927835
// 1 20.8 -9.6 -11.8 31.598039153
// 0 10.0 11.2 -19.73 -19.1
// 0 13.0 7.3 28.6 22.6
// 0 4.0 22.3 -17.6 1.3
// 1 -3.2 -14.0 16.6 30.9549661993
// 0 7.0 -3.1 5.8 -0.9
// 样例输出：
// 1
// 6
// 2
// 3
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 131100;  // 搬一次家，就多一个点
const double INF = 1e100, ALPHA = 0.7;
const double EPS = 1e-8;  // 小数算不准，离球面不超过这么多，就当成在球面上

int n, root;
double x[N][3];
int cam[N], where[N];       // cam[i]：第 i 个点是几号摄像头；where[c]：c 号摄像头现在是第几个点
bool alive[N];              // 搬走了的，点还留在树上，记成不在了
int ls[N], rs[N], sz[N];    // sz[i]：i 这一片，还在的有几个
double lo[N][3], hi[N][3];  // 只框住还在的
int a[N], k;
int* bad;
int badD;
double p[3], low, high;  // 现在问的球心；离球心的距离，平方以后，要在 low 和 high 之间
double A, B, last = 0.1;

void up(int i) {
    sz[i] = sz[ls[i]] + sz[rs[i]] + alive[i];
    for (int d = 0; d < 3; d++) {
        lo[i][d] = min(alive[i] ? x[i][d] : INF, min(lo[ls[i]][d], lo[rs[i]][d]));
        hi[i][d] = max(alive[i] ? x[i][d] : -INF, max(hi[ls[i]][d], hi[rs[i]][d]));
    }
}

// 按第 d 维，i 是不是排在 j 前面。一样大就比编号，这样随便哪两个点，都分得出先后
bool before(int i, int j, int d) { return x[i][d] != x[j][d] ? x[i][d] < x[j][d] : i < j; }

int build(int l, int r, int d) {
    if (l > r) return 0;
    int mid = (l + r) / 2;
    nth_element(a + l, a + mid, a + r + 1, [d](int i, int j) { return before(i, j, d); });
    int i = a[mid];
    ls[i] = build(l, mid - 1, (d + 1) % 3);
    rs[i] = build(mid + 1, r, (d + 1) % 3);
    up(i);
    return i;
}

void check(int& i, int d) {
    up(i);
    if (max(sz[ls[i]], sz[rs[i]]) > ALPHA * sz[i]) bad = &i, badD = d;
}

void insert(int& i, int j, int d) {
    if (!sz[i]) {  // 空的，或者一个都不在了：新来的直接占这个位置
        i = j;
        return;
    }
    insert(before(j, i, d) ? ls[i] : rs[i], j, (d + 1) % 3);
    check(i, d);
}

void erase(int& i, int j, int d) {
    if (i == j) alive[i] = false;
    else erase(before(j, i, d) ? ls[i] : rs[i], j, (d + 1) % 3);  // 加的时候怎么走的，现在还怎么走，就找到了
    check(i, d);
}

void collect(int i) {
    if (!i) return;
    if (alive[i]) a[++k] = i;  // 不在了的，这时候才扔掉
    collect(ls[i]);
    collect(rs[i]);
}

void rebuild() {
    if (!bad) return;
    k = 0;
    collect(*bad);
    *bad = build(1, k, badD);
    bad = nullptr;
}

// c 号摄像头放在 x[n]：第 n 个点就是它
void place(int c) {
    cam[n] = c;
    where[c] = n;
    alive[n] = true;
    up(n);
}

// 在 i 这一片里，找正好在球面上的，是几号摄像头。没有就是 0
int ask(int i) {
    double mn = 0, mx = 0, s = 0;  // 球心到这一片，再近也有多远，再远也只有多远；到 i 自己多远
    for (int d = 0; d < 3; d++) {
        double u = max({lo[i][d] - p[d], p[d] - hi[i][d], 0.0});
        double v = max(p[d] - lo[i][d], hi[i][d] - p[d]);
        mn += u * u;
        mx += v * v;
        s += (x[i][d] - p[d]) * (x[i][d] - p[d]);
    }
    if (mn > high || mx < low) return 0;  // 整片都在球外面（空的也算），或者整片都在球里面
    if (alive[i] && low <= s && s <= high) return cam[i];
    int c = ask(ls[i]);
    return c ? c : ask(rs[i]);
}

// 读一个数，解密。f 越往右越大，所以先二分出 s，再倒着算回 t。t 在 l～r 之间
double read(double l, double r) {
    double f;
    cin >> f;
    l = last * l + 1, r = last * r + 1;
    for (int i = 0; i < 60; i++) {
        double mid = (l + r) / 2;
        if (A * mid - B * sin(mid) < f) l = mid;
        else r = mid;
    }
    return (l - 1) / last;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int cams, m;
    cin >> cams >> m >> A >> B;
    for (int d = 0; d < 3; d++) lo[0][d] = INF, hi[0][d] = -INF;
    while (n < cams) {
        n++;
        a[n] = n;
        for (double& t : x[n]) cin >> t;
        place(n);
    }
    root = build(1, n, 0);
    while (m--) {
        int op;
        cin >> op;
        if (op == 0) {
            int c = read(1, cams) + 0.5;  // 算出来的可能是 2.9999999，要四舍五入
            erase(root, where[c], 0);
            rebuild();
            n++;
            for (double& t : x[n]) t = read(-100, 100);
            place(c);
            insert(root, n, 0);
            rebuild();
        } else {
            for (double& t : p) t = read(-100, 100);
            double r = read(0, 400);
            low = max(r - EPS, 0.0) * max(r - EPS, 0.0);
            high = (r + EPS) * (r + EPS);
            int c = ask(root);
            cout << c << "\n";
            last = c;
        }
    }
    return 0;
}
