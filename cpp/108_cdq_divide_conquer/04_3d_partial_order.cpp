// n 个东西，每个有 a、b、c 三个数。f(i) 是：除了它自己，三个数都不超过它的，有几个。
// 对每个 d（0 到 n-1），打印 f(i) 正好是 d 的有几个
// 对应原库：class170/Code01_3DPartialOrder1.java、class170/Code01_3DPartialOrder2.java
// 测试链接：https://www.luogu.com.cn/problem/P3810
//
// 输入：第一行 n（最大 10 万）、k（最大 20 万）；后面 n 行，每行 a、b、c，都在 1 到 k 之间
// 输出：n 行，依次是 d = 0、1、2……的个数
// 样例输入：
// 10 3
// 3 3 3
// 2 3 3
// 2 3 1
// 3 1 1
// 3 1 2
// 1 3 1
// 1 1 2
// 1 2 2
// 1 3 2
// 1 2 1
// 样例输出：
// 3
// 1
// 3
// 0
// 1
// 0
// 1
// 0
// 0
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, K = 200005;

int n, k;
struct Node {
    int a, b, c;
    int f;  // 三个数都不超过它的，数到了几个
} a[N];
int t[K];  // 树状数组：c 是几，就放在第几个位置
int ans[N];

void add(int p, int v) {
    for (; p <= k; p += p & -p) t[p] += v;
}

int ask(int p) {
    int s = 0;
    for (; p; p -= p & -p) s += t[p];
    return s;
}

bool byB(const Node& p, const Node& q) { return p.b < q.b; }

// 进来的时候，按 a 排着；出去的时候，变成按 b 排着
void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    // 左半边的 a 都不超过右半边的。b 靠两边都排好了，指针往后走；c 靠树状数组
    int i = l;
    for (int j = mid + 1; j <= r; j++) {
        while (i <= mid && a[i].b <= a[j].b) add(a[i++].c, 1);
        a[j].f += ask(a[j].c);
    }
    while (i > l) add(a[--i].c, -1);  // 放过几个，就拿走几个。整个清空的话，每次都要 k 步，太慢
    inplace_merge(a + l, a + mid + 1, a + r + 1, byB);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> a[i].a >> a[i].b >> a[i].c;
    // a 一样的，要接着比 b，再比 c：能给别人加 1 的，一定要排在前面
    sort(a + 1, a + n + 1, [](const Node& p, const Node& q) {
        return tie(p.a, p.b, p.c) < tie(q.a, q.b, q.c);
    });
    // 三个数全都一样的，互相都要算。可是只有左边的会给右边的加，
    // 所以排在后面、和它一模一样的，先给它加上
    for (int i = n - 1; i >= 1; i--) {
        bool same = a[i].a == a[i + 1].a && a[i].b == a[i + 1].b && a[i].c == a[i + 1].c;
        if (same) a[i].f = a[i + 1].f + 1;
    }
    cdq(1, n);
    for (int i = 1; i <= n; i++) ans[a[i].f]++;
    for (int i = 0; i < n; i++) cout << ans[i] << "\n";
    return 0;
}
