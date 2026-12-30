// 平面上一开始有 n 个点。有两种操作：多了一个点；问离 (x, y) 最近的点有多远（横着、竖着走）
// 对应原库：class170/Code06_AngelDoll1.java、class170/Code06_AngelDoll2.java
// 测试链接：https://www.luogu.com.cn/problem/P4169
//
// 输入：第一行 n、m（最大都是 30 万）；后面 n 行，每行 x、y，一开始就有的点；再后面 m 行，每行一个操作：
//       1 x y：多了一个点 (x, y)
//       2 x y：问离 (x, y) 最近的点有多远
//       坐标在 0 到 10^6 之间
// 输出：每问一行，最近的距离
// 样例输入：
// 2 3
// 1 1
// 2 3
// 2 1 2
// 1 3 3
// 2 4 2
// 样例输出：
// 1
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 600005, V = 1000001, INF = 1e9;

int n, m, cnt;
struct Event {
    int x, y;
    int id;    // 0 是多了一个点；不是 0，就是第 id 问
} e[N], a[N];  // e 是原来的样子；a 是转过方向的，拿去做分治
int t[V + 1];  // 树状数组，管最大值：y 是几，x + y 就放在第几个位置
int ans[N];

void add(int p, int v) {
    for (; p <= V; p += p & -p) t[p] = max(t[p], v);
}

void clear(int p) {
    for (; p <= V; p += p & -p) t[p] = -INF;
}

int ask(int p) {
    int s = -INF;
    for (; p; p -= p & -p) s = max(s, t[p]);
    return s;
}

bool byX(const Event& p, const Event& q) { return p.x < q.x; }

// 进来的时候，按先后排着；出去的时候，变成按 x 排着
void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    // 只看在左下方的点：离它的距离是 (x + y) - (点的 x + y)，所以要找点的 x + y 最大的
    int i = l;
    for (int j = mid + 1; j <= r; j++) {
        for (; i <= mid && a[i].x <= a[j].x; i++)
            if (a[i].id == 0) add(a[i].y, a[i].x + a[i].y);
        int id = a[j].id;
        if (id) ans[id] = min(ans[id], a[j].x + a[j].y - ask(a[j].y));
    }
    while (i > l)
        if (a[--i].id == 0) clear(a[i].y);  // 碰过的格子，全都变回"没有"
    inplace_merge(a + l, a + mid + 1, a + r + 1, byX);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n + m; i++) {
        int op = 1, x, y;
        if (i > n) cin >> op;
        cin >> x >> y;
        e[i] = {x + 1, y + 1, op == 2 ? ++cnt : 0};  // 坐标加 1：树状数组没有第 0 个位置
    }
    fill(t, t + V + 1, -INF);
    fill(ans, ans + cnt + 1, INF);
    // 点可能在四个方向。左右翻一翻，上下翻一翻，每个方向都会轮到一次，变成在左下方
    for (int k = 0; k < 4; k++) {
        for (int i = 1; i <= n + m; i++) {
            a[i] = e[i];
            if (k & 1) a[i].x = V + 1 - a[i].x;
            if (k & 2) a[i].y = V + 1 - a[i].y;
        }
        cdq(1, n + m);
    }
    for (int i = 1; i <= cnt; i++) cout << ans[i] << "\n";
    return 0;
}
