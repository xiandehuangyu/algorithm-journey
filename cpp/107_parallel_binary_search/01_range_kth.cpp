// 有 n 个数，m 次问：第 l 个到第 r 个里面，第 k 小的数是几？
// 对应原库：class168/Code01_RangeKth1.java、class168/Code01_RangeKth3.java（写法 1）
// 对应原库：class168/Code01_RangeKth2.java、class168/Code01_RangeKth4.java（写法 2）
// 测试链接：https://www.luogu.com.cn/problem/P3834
//
// 输入：第一行 n、m（最大都是 2 × 10^5）；第二行 n 个数，每个数在 0 到 10^9 之间；后面 m 行，每行 l、r、k
// 输出：每次问，打印一行
// 样例输入：
// 5 5
// 25957 6405 15770 26287 26465
// 2 2 1
// 3 4 1
// 4 5 1
// 1 2 2
// 4 4 1
// 样例输出：
// 6405
// 15770
// 26287
// 25957
// 26287

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int n, m;
int a[N], pos[N];              // pos[i]：第 i 小的数，在第几个位置
int x[N], y[N], k[N], ans[N];  // 第 i 次问：第 x[i] 个到第 y[i] 个里，第 k[i] 小
int t[N];                      // 树状数组：每个位置，有没有放数

void add(int p, int v) {
    for (; p <= n; p += p & -p) t[p] += v;
}

int sum(int p) {
    int s = 0;
    for (; p; p -= p & -p) s += t[p];
    return s;
}

// q 里的这些问，答案都在第 l 小到第 r 小的数里
// 进来的时候，树状数组是空的；比第 l 小的数还小的，都已经从 k 里减掉了
void solve(int l, int r, const vector<int>& q) {
    if (q.empty()) return;
    if (l == r) {
        for (int i : q) ans[i] = a[pos[l]];
        return;
    }
    int mid = (l + r) / 2;
    for (int i = l; i <= mid; i++) add(pos[i], 1);  // 小的一半放进去。只放一次，这一堆问一起用
    vector<int> L, R;
    for (int i : q) {
        int c = sum(y[i]) - sum(x[i] - 1);
        if (k[i] <= c) L.push_back(i);
        else k[i] -= c, R.push_back(i);  // 小的一半不够，这 c 个都比要找的小，先去掉
    }
    for (int i = l; i <= mid; i++) add(pos[i], -1);  // 拿走，变回空的
    solve(l, mid, L);
    solve(mid + 1, r, R);
}

int now;  // 写法 2 用的：树状数组里，现在放着最小的几个数

// 写法 2：不清空。要用最小的 mid 个数，就从现在的 now 个，多退少补
void solve2(int l, int r, const vector<int>& q) {
    if (q.empty()) return;
    if (l == r) {
        for (int i : q) ans[i] = a[pos[l]];
        return;
    }
    int mid = (l + r) / 2;
    while (now < mid) add(pos[++now], 1);
    while (now > mid) add(pos[now--], -1);
    vector<int> L, R;
    for (int i : q)  // 放着的是最小的 mid 个，一个都不少，所以 k 不用减
        if (k[i] <= sum(y[i]) - sum(x[i] - 1)) L.push_back(i);
        else R.push_back(i);
    solve2(l, mid, L);
    solve2(mid + 1, r, R);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i], pos[i] = i;
    sort(pos + 1, pos + n + 1, [](int i, int j) { return a[i] < a[j]; });
    vector<int> q;
    for (int i = 1; i <= m; i++) cin >> x[i] >> y[i] >> k[i], q.push_back(i);
    solve(1, n, q);  // 换成 solve2(1, n, q)，答案一样
    for (int i = 1; i <= m; i++) cout << ans[i] << "\n";
    return 0;
}
