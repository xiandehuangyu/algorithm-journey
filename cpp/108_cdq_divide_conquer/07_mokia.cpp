// w 行 w 列的格子，一开始都是空的。有两种操作：一个格子里多了几个人；问一个矩形里，现在有几个人
// 对应原库：class170/Code05_Mokia1.java、class170/Code05_Mokia2.java
// 测试链接：https://www.luogu.com.cn/problem/P4390
//
// 输入：第一行 0 w（w 最大 200 万）；后面每行一个操作，直到 3 为止：
//       1 x y v：格子 (x, y) 里多了 v 个人（最多 1 万）。这种不超过 16 万个
//       2 x1 y1 x2 y2：问 x 在 x1 到 x2 之间、y 在 y1 到 y2 之间，有几个人。这种不超过 1 万个
//       3：结束
// 输出：每问一行，有几个人
// 样例输入：
// 0 4
// 1 2 3 3
// 2 1 1 3 3
// 1 2 2 2
// 2 2 2 3 4
// 3
// 样例输出：
// 3
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, W = 2000005;

int w, cnt, m;
struct Event {
    int x, y;
    int id;  // 0 是来了人；不是 0，就是第 id 问的一个角
    int v;   // 来了几个人。问的话：要加上（1），还是要减掉（-1）
} a[N];
int t[W];  // 树状数组：y 是几，人就放在第几个位置
int ans[N];

void add(int p, int v) {
    for (; p <= w; p += p & -p) t[p] += v;
}

int ask(int p) {
    int s = 0;
    for (; p; p -= p & -p) s += t[p];
    return s;
}

bool byX(const Event& p, const Event& q) { return p.x < q.x; }

// 进来的时候，按先后排着；出去的时候，变成按 x 排着
void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    // 左半边的事都更早。先后已经不用管了，剩下的就是题目 4：x 靠指针，y 靠树状数组
    int i = l;
    for (int j = mid + 1; j <= r; j++) {
        for (; i <= mid && a[i].x <= a[j].x; i++)
            if (a[i].id == 0) add(a[i].y, a[i].v);
        if (a[j].id) ans[a[j].id] += a[j].v * ask(a[j].y);
    }
    while (i > l)
        if (a[--i].id == 0) add(a[i].y, -a[i].v);
    inplace_merge(a + l, a + mid + 1, a + r + 1, byX);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int op;
    cin >> op >> w;
    while (cin >> op && op != 3) {
        if (op == 1) {
            int x, y, v;
            cin >> x >> y >> v;
            a[++cnt] = {x, y, 0, v};
        } else {
            int x1, y1, x2, y2;
            cin >> x1 >> y1 >> x2 >> y2;
            m++;
            a[++cnt] = {x2, y2, m, 1};
            a[++cnt] = {x1 - 1, y2, m, -1};
            a[++cnt] = {x2, y1 - 1, m, -1};
            a[++cnt] = {x1 - 1, y1 - 1, m, 1};
        }
    }
    cdq(1, cnt);  // 读进来的时候，就是按先后排着的，不用再排
    for (int i = 1; i <= m; i++) cout << ans[i] << "\n";
    return 0;
}
