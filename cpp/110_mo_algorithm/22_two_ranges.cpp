// n 个数，问 m 次，每次给两段。每一种数，在第一段里有几个，乘上在第二段里有几个，全加起来是多少
// 对应原库：class179/Code02_SimpleQuery1.java、class179/Code02_SimpleQuery2.java
// 测试链接：https://www.luogu.com.cn/problem/P5268
//
// 输入：第一行 n；第二行 n 个数（1 到 n）；第三行 m；后面 m 行，每行 l1、r1、l2、r2。n 和 m 最大 5 万
// 输出：每问一行，加起来是多少
// 样例输入：
// 5
// 1 1 1 1 1
// 2
// 1 2 3 4
// 1 1 4 4
// 样例输出：
// 4
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;

int n, m, B;
int a[N];
struct Ask {  // 前 l 个一组，前 r 个一组，算出来，乘 sgn，加给第 id 问
    int l, r, id, sgn;
} q[4 * N];
int cl[N], cr[N];  // 前 l 个里，每种数有几个；前 r 个里，每种数有几个
long long sum, ans[N];

// 左边一组多一个 v，它和右边的每一个 v，都能配一次
void addL(int v) { cl[v]++, sum += cr[v]; }
void delL(int v) { cl[v]--, sum -= cr[v]; }
void addR(int v) { cr[v]++, sum += cl[v]; }
void delR(int v) { cr[v]--, sum -= cl[v]; }

bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    return s % 2 ? x.r > y.r : x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    cin >> m;
    int c = 0;
    for (int i = 0; i < m; i++) {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;
        // 一段，就是前 r 个减去前 l - 1 个。两段乘起来，拆成四份
        q[c++] = {r1, r2, i, 1};
        q[c++] = {r1, l2 - 1, i, -1};
        q[c++] = {l1 - 1, r2, i, -1};
        q[c++] = {l1 - 1, l2 - 1, i, 1};
    }
    B = max(1, int(n / sqrt(c)));  // 一共有 4m 问，不是 m 问
    sort(q, q + c, before);
    int l = 0, r = 0;  // 两组一开始都是空的。各管各的，先动哪一个都行
    for (int i = 0; i < c; i++) {
        auto [x, y, id, sgn] = q[i];
        while (l < x) addL(a[++l]);
        while (l > x) delL(a[l--]);
        while (r < y) addR(a[++r]);
        while (r > y) delR(a[r--]);
        ans[id] += sgn * sum;
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
