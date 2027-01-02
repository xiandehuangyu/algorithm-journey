// n 个人比赛，分数都是正数。有 s 句话，每句是一个人 A 说的：
//   第 1 种：我的分数，要是没有达到 B 的 k 倍，我就请客
//   第 2 种：B 的分数，要是达到了我的 k 倍，我就请客
// 现在放宽一点：第 1 种，达到 k - T 倍就不用请客；第 2 种，没有达到 k + T 倍就不用请客。
// 已经知道 t 个人的分数。T 最大是多少，还是一定有人要请客
// 对应原库：class142/Code04_Measurer1.java、class142/Code04_Measurer2.java
// 测试链接：https://www.luogu.com.cn/problem/P4926
//
// 输入：第一行 n s t（最大 1000）；接着 s 行，每行 o A B k（o 是第几种，k 从 1 到 10）；再 t 行，每行 C x：C 的分数是 x（最大 10^9）
// 输出：最大的 T，误差不超过 0.0001。T 要是正数，没有这样的 T，打印 -1
// 样例输入：
// 3 2 3
// 1 2 1 10
// 2 2 3 6
// 1 1
// 2 6
// 3 9
// 样例输出：
// 4.000000

#include <bits/stdc++.h>
using namespace std;

const int N = 1005, M = 3005;  // s + 2 * t 条边
int n, s, t, cnt, op[N], A[N], B[N], k[N], C[N], score[N], a[M], b[M];
double c[M], x[N];

// 取了对数，乘就变成加：y 最多比 x 大 z
void add(int from, int to, double len) {
    cnt++;
    a[cnt] = from;
    b[cnt] = to;
    c[cnt] = len;
}

// 谁都不想请客，把所有的条件写出来。有矛盾，就是一定有人要请客
bool bad(double T) {
    cnt = 0;
    for (int i = 1; i <= s; i++) {
        if (op[i] == 2) add(A[i], B[i], log(k[i] + T));      // B 最多是 A 的 k + T 倍
        else if (k[i] > T) add(A[i], B[i], -log(k[i] - T));  // B 最多是 A 的 1 / (k - T) 倍
        // k - T 不是正数的时候，怎么都能达到，不用管
    }
    for (int i = 1; i <= t; i++) {
        double v = log(score[i]);  // 0 号点就是 0。正好是 v：最多比 0 号大 v，0 号也最多比它大 -v
        add(0, C[i], v);
        add(C[i], 0, -v);
    }
    fill(x, x + n + 1, 0);
    for (int r = 1; r <= n + 1; r++) {  // 加上 0 号点，一共 n + 1 个点
        bool change = false;
        for (int i = 1; i <= cnt; i++)
            if (x[b[i]] > x[a[i]] + c[i]) {
                x[b[i]] = x[a[i]] + c[i];
                change = true;
            }
        if (!change) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> s >> t;
    for (int i = 1; i <= s; i++) cin >> op[i] >> A[i] >> B[i] >> k[i];
    for (int i = 1; i <= t; i++) cin >> C[i] >> score[i];
    double l = 0, r = 1e9;  // 分数最大 10^9，倍数也不会更大
    for (int i = 1; i <= 60; i++) {
        double mid = (l + r) / 2;
        if (bad(mid)) l = mid;  // 放宽了这么多，还是一定有人请客，再放宽一点
        else r = mid;
    }
    if (l == 0) cout << "-1\n";  // 一次都没有成功，再小的 T 都不行
    else cout << fixed << setprecision(6) << l << "\n";
    return 0;
}
