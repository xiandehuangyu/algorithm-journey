// 有 n 个点，每个点有 a、b、c、d 四个数。挑一些点排成一排，要求从前往后，四个数都不变小。最多能挑几个？
// a 先排好；b 交给树状数组；c 和 d 交给 K-D 树：树状数组的每一格里，放一棵 K-D 树
// 对应原库：class206/Code03_4DPartialOrder1.java、class206/Code03_4DPartialOrder2.java
// 测试链接：https://www.luogu.com.cn/problem/P3769
//
// 输入：第一行 n（最大 50000）；后面 n 行，每行 a b c d，在 -10^9 到 10^9 之间
// 输出：一行，最多能挑几个
// 样例输入：
// 4
// 2 3 33 2333
// 2 3 33 2333
// 2 3 33 2333
// 2 3 33 2333
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 50005, M = 450005;  // M：所有的 K-D 树，一共有几个点
const int INF = 2e9;

int n;
array<int, 4> e[N];  // 一个点的 a、b、c、d
int ord[N], rk[N];   // 按 b 从小到大，第 r 个是 ord[r]；反过来，第 i 个点排第 rk[i]
int root[N], st[N];  // 树状数组的第 i 格：树的头是谁；管着的那几个，编号从 st[i] 开始
int x[M][2];         // 放在平面上：横坐标是 c，纵坐标是 d
int ls[M], rs[M], fa[M];
int lo[M][2], hi[M][2];
int f[M], mx[M];  // f[i]：以它结尾，最多几个，还没有算出来就是 0；mx[i]：i 这一片里，最大的 f
int a[M];

int build(int l, int r, int d) {
    if (l > r) return 0;
    int mid = (l + r) / 2;
    nth_element(a + l, a + mid, a + r + 1, [d](int i, int j) { return x[i][d] < x[j][d]; });
    int i = a[mid];
    ls[i] = build(l, mid - 1, !d);
    rs[i] = build(mid + 1, r, !d);
    fa[ls[i]] = fa[rs[i]] = i;
    for (int k = 0; k < 2; k++) {
        lo[i][k] = min(x[i][k], min(lo[ls[i]][k], lo[rs[i]][k]));
        hi[i][k] = max(x[i][k], max(hi[ls[i]][k], hi[rs[i]][k]));
    }
    return i;
}

// 按 b 排第 r 的那个点，算出来是 v 了，把它在的每一棵树都填上
void update(int r, int v) {
    for (int i = r; i <= n; i += i & -i) {
        int j = st[i] + r - (i - (i & -i)) - 1;  // 第 i 格管着 i - lowbit(i) + 1 到 i，r 是里面的第几个
        f[j] = v;
        for (; j; j = fa[j]) mx[j] = max(mx[j], v);
    }
}

int C, D, best;  // 现在的点的 c 和 d；前面最多能挑几个

// i 这一片里，c 和 d 都不超过的，f 最大是几
void ask(int i) {
    if (mx[i] <= best) return;  // 不会比手里的更好。没有算出来的，也在这里回去
    if (lo[i][0] > C || lo[i][1] > D) return;
    if (hi[i][0] <= C && hi[i][1] <= D) {
        best = mx[i];
        return;
    }
    if (x[i][0] <= C && x[i][1] <= D) best = max(best, f[i]);
    ask(ls[i]);
    ask(rs[i]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        for (int& v : e[i]) cin >> v;
        ord[i] = i;
    }
    sort(e + 1, e + n + 1);  // 先比 a，一样再比 b、c、d：能排在 i 前面的，一定都在 i 前面
    // b 一样的，不能换先后，前面的才能给后面的用
    stable_sort(ord + 1, ord + n + 1, [](int i, int j) { return e[i][1] < e[j][1]; });
    for (int k = 0; k < 2; k++) lo[0][k] = INF, hi[0][k] = -INF;
    int tot = 0;
    for (int i = 1; i <= n; i++) {
        rk[ord[i]] = i;
        st[i] = tot + 1;
        for (int r = i - (i & -i) + 1; r <= i; r++) {  // 点都知道了，每一格的树先建好，f 以后再填
            tot++;
            x[tot][0] = e[ord[r]][2], x[tot][1] = e[ord[r]][3];
            a[tot] = tot;
        }
        root[i] = build(st[i], tot, 0);
    }
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        C = e[i][2], D = e[i][3], best = 0;
        for (int r = rk[i]; r; r -= r & -r) ask(root[r]);
        update(rk[i], best + 1);
        ans = max(ans, best + 1);
    }
    cout << ans << "\n";
    return 0;
}
