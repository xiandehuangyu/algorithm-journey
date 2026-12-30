// 有 n 个数，m 次操作：改掉一个数；或者问第 l 个到第 r 个里面，第 k 小的数是几
// 对应原库：class169/Code02_DynamicRankings1.java、class169/Code02_DynamicRankings2.java
// 测试链接：https://www.luogu.com.cn/problem/P2617
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数，每个数在 0 到 10^9 之间；后面 m 行，有两种：
//       Q l r k：问第 l 个到第 r 个里面，第 k 小的数
//       C x y：把第 x 个数改成 y（0 到 10^9）
// 输出：每次问，打印一行
// 样例输入：
// 5 3
// 3 2 1 4 7
// Q 1 4 3
// C 2 6
// Q 2 5 3
// 样例输出：
// 3
// 6

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, V = 1000000000;

int n, m, cnt;
int a[N];
struct Event {
    int op, x, y, k;  // op 是 1：第 x 个位置，来了一个 y；op 是 -1：第 x 个位置，走了一个 y
} e[N * 3];           // op 是 0：问第 x 个到第 y 个里，第 k 小
int ans[N * 3];
int t[N];

void add(int p, int v) {
    for (; p <= n; p += p & -p) t[p] += v;
}

int sum(int p) {
    int s = 0;
    for (; p; p -= p & -p) s += t[p];
    return s;
}

// q 里有来的、走的、问的，按先后排着。来的和走的，数都在 l 到 r 之间；问的，答案都在 l 到 r 之间
void solve(int l, int r, const vector<int>& q) {
    if (q.empty()) return;
    if (l == r) {
        for (int i : q) ans[i] = l;
        return;
    }
    int mid = (l + r) / 2;
    vector<int> L, R;
    for (int i : q) {  // 从早到晚，一件一件地做
        auto& [op, x, y, k] = e[i];
        if (op) {
            if (y <= mid) add(x, op), L.push_back(i);
            else R.push_back(i);
        } else {
            int c = sum(y) - sum(x - 1);  // 问的这一刻，小的一半里有几个
            if (k <= c) L.push_back(i);
            else k -= c, R.push_back(i);
        }
    }
    for (int i : L)
        if (e[i].op) add(e[i].x, -e[i].op);  // 来过的拿走，走掉的放回来，变回空的
    solve(l, mid, L);
    solve(mid + 1, r, R);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i], e[++cnt] = {1, i, a[i], 0};
    while (m--) {
        char c;
        int x, y, k;
        cin >> c >> x >> y;
        if (c == 'Q') {
            cin >> k;
            e[++cnt] = {0, x, y, k};
        } else {
            e[++cnt] = {-1, x, a[x], 0};  // 改，就是旧的走了，新的来了
            e[++cnt] = {1, x, y, 0};
            a[x] = y;
        }
    }
    vector<int> q(cnt);
    iota(q.begin(), q.end(), 1);
    solve(0, V, q);
    for (int i = 1; i <= cnt; i++)
        if (e[i].op == 0) cout << ans[i] << "\n";
    return 0;
}
