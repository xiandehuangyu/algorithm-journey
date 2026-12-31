// n 个数。m 次操作：第 l 个到第 r 个里，是 x 的全都变成 y；或者问，第 l 个到第 r 个里，第 k 小的是几
// 对应原库：class174/Code01_FutureDiary1.java、class174/Code01_FutureDiary2.java
// 测试链接：https://www.luogu.com.cn/problem/P4119
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数（1 到 10^5）；后面 m 行，有两种：
//       1 l r x y：第 l 个到第 r 个里，是 x 的全都变成 y
//       2 l r k：问第 l 个到第 r 个里，第 k 小的是几
// 输出：每问一行，第 k 小的数
// 样例输入：
// 3 3
// 2 3 3
// 2 1 3 1
// 1 1 3 3 1
// 2 1 3 2
// 样例输出：
// 2
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, B = 320, V = 320;  // 位置 B 个一块，数值 V 个一块

int n, m;
int g[N];                       // 第 i 个位置，是它那一块的第几组。同一块里，一样的数在同一组
short id[N][N / B + 1];         // id[v][k]：第 k 块里，v 是第几组。0 是这一块没有 v
int val[N / B + 1][B + 2];      // val[k][p]：第 k 块的第 p 组，是哪个数
int siz[N / B + 1][B + 2];      // siz[k][p]：第 k 块的第 p 组，有几个
int cnt[N][N / B + 2];          // cnt[v][k]：前 k 块里，有几个 v
int big[N / V + 1][N / B + 2];  // big[w][k]：前 k 块里，数值在第 w 块的有几个
int t[N], tb[N / V + 1];        // 零散的那些：每个数有几个，数值的每一块有几个

// 第 k 块里，v 是第几组。还没有的话，找一个空着的组给它
int group(int k, int v) {
    if (!id[v][k]) {
        int p = 1;
        while (siz[k][p]) p++;
        id[v][k] = p, val[k][p] = v;
    }
    return id[v][k];
}

// 第 k 块里，位置 l 到 r，x 全都变成 y。返回变了几个
int turn(int k, int l, int r, int x, int y) {
    int p = id[x][k], c = 0;
    if (!p) return 0;
    if (r - l + 1 == B && !id[y][k]) {  // 整块都要变，这一块又没有 y：这一组改个名字就行
        id[y][k] = p, id[x][k] = 0, val[k][p] = y;
        return siz[k][p];
    }
    for (int i = l; i <= r; i++)  // 不然的话，一个一个搬到 y 那一组
        if (g[i] == p) g[i] = group(k, y), c++;
    siz[k][p] -= c, siz[k][id[y][k]] += c;
    if (!siz[k][p]) id[x][k] = 0;  // 一个都不剩了，这一组空出来
    return c;
}

void change(int l, int r, int x, int y) {
    if (x == y) return;
    int c = 0;  // 从左到右，一共变了几个
    for (int k = l / B; k * B < n; k++) {
        if (k <= r / B) c += turn(k, max(l, k * B), min(r, k * B + B - 1), x, y);
        cnt[x][k + 1] -= c, cnt[y][k + 1] += c;
        big[x / V][k + 1] -= c, big[y / V][k + 1] += c;
    }
}

int kth(int l, int r, int k) {
    int x = l / B + 1, y = r / B;  // 中间的整块，是第 x 块到第 y - 1 块
    if (x > y) x = y;
    for (int i = l; i <= r; i++) {
        if (i == x * B) i = y * B;
        int v = val[i / B][g[i]];
        t[v]++, tb[v / V]++;
    }
    int w = 0, v;
    for (;; w++) {  // 先看第 k 小的，在数值的哪一块
        int c = big[w][y] - big[w][x] + tb[w];
        if (k <= c) break;
        k -= c;
    }
    for (v = w * V;; v++) {  // 再在这一块里，一个数一个数地看
        int c = cnt[v][y] - cnt[v][x] + t[v];
        if (k <= c) break;
        k -= c;
    }
    for (int i = l; i <= r; i++) {
        if (i == x * B) i = y * B;
        int z = val[i / B][g[i]];
        t[z] = tb[z / V] = 0;
    }
    return v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        int v, k = i / B;
        cin >> v;
        g[i] = group(k, v);
        siz[k][g[i]]++;
        cnt[v][k + 1]++, big[v / V][k + 1]++;
    }
    for (int v = 0; v < N; v++)
        for (int k = 0; k * B < n; k++) cnt[v][k + 1] += cnt[v][k];
    for (int w = 0; w <= N / V; w++)
        for (int k = 0; k * B < n; k++) big[w][k + 1] += big[w][k];
    while (m--) {
        int op, l, r, x, y;
        cin >> op >> l >> r >> x;
        l--, r--;
        if (op == 1) {
            cin >> y;
            change(l, r, x, y);
        } else {
            cout << kth(l, r, x) << "\n";
        }
    }
    return 0;
}
