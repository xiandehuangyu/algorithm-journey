// 1 到 n 每个数正好出现一次，排成一排。问 m 次：把第 l 个到第 r 个里的数，从小到大排好，
// 每两个挨着的，看它们原来的位置隔多远，全都加起来是多少
// 对应原库：class177/Code06_BaldChief1.java、class177/Code06_BaldChief2.java
// 测试链接：https://www.luogu.com.cn/problem/P8078
//
// 输入：第一行 n、m（最大都是 50 万）；第二行 n 个数；后面 m 行，每行 l、r
// 输出：每问一行，加起来是多少
// 样例输入：
// 5 2
// 5 4 2 3 1
// 3 4
// 2 5
// 样例输出：
// 1
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

int n, m, B;
int a[N];
struct Ask {
    int l, r, id;
} q[N];
struct Node {
    int pos;       // 这个数在第几个位置
    int pre, nxt;  // 窗口里的数，从小到大排，它的前一个、后一个是谁
} t[N];            // 三样放在一起，比分成三排放快一点：每次都要一起用
long long sum, ans[N];

int dis(int u, int v) { return abs(t[u].pos - t[v].pos); }

// 把 v 拿走，它的前一个和后一个就挨着了
void del(int v) {
    int x = t[v].pre, y = t[v].nxt;
    sum += dis(x, y) - dis(x, v) - dis(v, y);
    t[x].nxt = y, t[y].pre = x;
}

// 放回来。v 自己还记得，拿走的时候，前一个和后一个是谁
void back(int v) { t[t[v].pre].nxt = t[t[v].nxt].pre = v; }

bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, e = y.l / B;
    if (s != e) return s < e;
    return x.r > y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i], t[a[i]].pos = i;
    // 两头多放两个假的数，0 和 n + 1，位置都当成 0。这样每个数都有前一个、后一个，不用另外判断
    for (int v = 0; v <= n; v++) t[v].nxt = v + 1, t[v + 1].pre = v, sum += dis(v, v + 1);
    for (int i = 0; i < m; i++) cin >> q[i].l >> q[i].r, q[i].id = i;
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);
    int l = 1;
    for (int i = 0; i < m;) {
        int k = q[i].l / B, s = max(1, k * B);
        while (l < s) del(a[l++]);
        long long whole = sum;
        int r = n;
        for (; i < m && q[i].l / B == k; i++) {
            auto [x, y, id] = q[i];
            while (r > y) del(a[r--]);
            long long old = sum;
            for (int j = s; j < x; j++) del(a[j]);
            ans[id] = sum - dis(0, t[0].nxt) - dis(t[n + 1].pre, n + 1);  // 和假的数隔多远，不能算
            for (int j = x - 1; j >= s; j--) back(a[j]);                  // 倒着放回来，一步一步退回去
            sum = old;
        }
        while (r < n) back(a[++r]);
        sum = whole;
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
