// 1 到 n 排成一排，每次删掉一个数，一共删 m 次。每次删之前，逆序对（左边的数比右边的大）有几对
// 对应原库：class170/Code02_DynamicInversion1.java、class170/Code02_DynamicInversion2.java
// 测试链接：https://www.luogu.com.cn/problem/P3157
//
// 输入：第一行 n（最大 10 万）、m（最大 5 万）；后面 n 行，每行一个数，是 1 到 n 的一个排列；
//       再后面 m 行，依次删掉哪个数
// 输出：m 行，每次删之前，有几对
// 样例输入：
// 5 4
// 1
// 5
// 3
// 4
// 2
// 5
// 1
// 4
// 2
// 样例输出：
// 5
// 2
// 2
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, cnt;
struct Event {
    int p, x;  // 第 p 个位置上，数 x
    int v;     // 来了（1），还是走了（-1）
    int id;    // 走的话，是第几次删；来的都是 0
} a[N * 2];
int pos[N], t[N];  // 树状数组：数是几，就放在第几个位置
long long ans[N];  // ans[i]：第 i 次删，让逆序对多了几对（是负的）。ans[0] 是一开始有几对

void add(int p, int v) {
    for (; p <= n; p += p & -p) t[p] += v;
}

int ask(int p) {
    int s = 0;
    for (; p; p -= p & -p) s += t[p];
    return s;
}

bool byPos(const Event& u, const Event& v) { return u.p < v.p; }

// 进来的时候，按先后排着；出去的时候，变成按位置排着
void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    // 左半边的事都更早。先数在它左边、比它大的：从左往右走
    int i = l;
    for (int j = mid + 1; j <= r; j++) {
        for (; i <= mid && a[i].p < a[j].p; i++) add(a[i].x, a[i].v);
        ans[a[j].id] += a[j].v * (ask(n) - ask(a[j].x));
    }
    while (i > l) i--, add(a[i].x, -a[i].v);
    // 再数在它右边、比它小的：从右往左走
    i = mid;
    for (int j = r; j > mid; j--) {
        for (; i >= l && a[i].p > a[j].p; i--) add(a[i].x, a[i].v);
        ans[a[j].id] += a[j].v * ask(a[j].x - 1);
    }
    while (i < mid) i++, add(a[i].x, -a[i].v);
    inplace_merge(a + l, a + mid + 1, a + r + 1, byPos);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1, x; i <= n; i++) {
        cin >> x;
        pos[x] = i;
        a[++cnt] = {i, x, 1, 0};
    }
    for (int i = 1, x; i <= m; i++) {
        cin >> x;
        a[++cnt] = {pos[x], x, -1, i};
    }
    cdq(1, cnt);
    for (int i = 0; i < m; i++) {
        if (i) ans[i] += ans[i - 1];  // 一开始的，加上前 i 次的变化，就是删第 i + 1 次之前的
        cout << ans[i] << "\n";
    }
    return 0;
}
