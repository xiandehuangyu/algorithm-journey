// 一开始有 n 件东西，每件有价值 v、重量 w。一共 q 次操作，有三种：
// 1 v w：多一件价值 v、重量 w 的，编号接着往下排
// 2 x：第 x 件没有了
// 3：把现在有的东西，装进一个能装 m 重的包里，最多能装多少价值，叫 s(m)。对 m = 1 到 k，
//    打印 s(1) + s(2) * P + s(3) * P^2 + …… + s(k) * P^(k - 1)，除以 10^9 + 7 的余数，P = 10^7 + 19
// 对应原库：class167/Code01_MuseumRobbery1.java、class167/Code01_MuseumRobbery2.java
// 测试链接：https://www.luogu.com.cn/problem/CF601E
//
// 输入：第一行 n（最大 5000）、k（最大 1000）；下面 n 行，每行 v（最大 100 万）、w（最大 1000）；
//       再一行 q（最大 3 万）；下面 q 行，每行一个操作。操作 1 最多 1 万次
// 输出：每个操作 3，打印一行
// 样例输入：
// 3 10
// 30 4
// 60 6
// 5 1
// 9
// 3
// 1 42 5
// 1 20 3
// 3
// 2 2
// 2 4
// 3
// 1 40 6
// 3
// 样例输出：
// 556674384
// 168191145
// 947033915
// 181541912

#include <bits/stdc++.h>
using namespace std;

const int N = 15005, Q = 30005, P = 10000019, MOD = 1000000007;

int n, k, q, op[Q];
int v[N], w[N];
int from[N];  // from[i]：第 i 件，是第几次操作的时候来的。0 是已经没有了
long long ans[Q];
vector<int> g[Q << 2];

void add(int i, int l, int r, int x, int y, int id) {
    if (x > y) return;
    if (x <= l && r <= y) {
        g[i].push_back(id);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) add(i << 1, l, mid, x, y, id);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, id);
}

// d[j]：一路上遇到的东西，装进能装 j 重的包里，最多多少价值
// d 前面没有写 &，所以传进来的时候就抄了一份。在这里怎么改，上一层的都不会变，也就不用退
void go(int i, int l, int r, vector<int> d) {
    for (int id : g[i])
        for (int j = k; j >= w[id]; j--) d[j] = max(d[j], d[j - w[id]] + v[id]);
    if (l == r) {
        if (op[l] == 3)
            for (int j = k; j >= 1; j--) ans[l] = (ans[l] * P + d[j]) % MOD;
        return;
    }
    int mid = (l + r) >> 1;
    go(i << 1, l, mid, d);
    go(i << 1 | 1, mid + 1, r, d);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> v[i] >> w[i], from[i] = 1;
    cin >> q;
    for (int i = 1; i <= q; i++) {
        cin >> op[i];
        if (op[i] == 1) {
            n++;
            cin >> v[n] >> w[n];
            from[n] = i;
        }
        if (op[i] == 2) {
            int x;
            cin >> x;
            add(1, 1, q, from[x], i - 1, x);
            from[x] = 0;
        }
    }
    for (int i = 1; i <= n; i++)
        if (from[i]) add(1, 1, q, from[i], q, i);
    go(1, 1, q, vector<int>(k + 1));
    for (int i = 1; i <= q; i++)
        if (op[i] == 3) cout << ans[i] << "\n";
    return 0;
}
