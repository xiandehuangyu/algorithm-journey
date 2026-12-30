// 平面上有 n 个基站，每个有自己的功率。问 m 次：一个矩形里（边上也算），基站的功率加起来是多少
// 对应原库：class170/Code04_TaskOfC1.java、class170/Code04_TaskOfC2.java
// 测试链接：https://www.luogu.com.cn/problem/P3755
//
// 输入：第一行 n、m（最大都是 10 万）；后面 n 行，每行 x、y、p：基站的位置和功率；
//       再后面 m 行，每行 x1、y1、x2、y2：问 x 在 x1 到 x2 之间、y 在 y1 到 y2 之间的基站。
//       所有的数，都在 -2^31 到 2^31 - 1 之间
// 输出：每问一行，功率的总和
// 样例输入：
// 4 2
// 0 0 1
// 0 1 2
// 2 2 4
// 1 0 8
// 0 0 1 1
// 1 1 5 6
// 样例输出：
// 11
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, cnt;
struct Node {
    long long x, y;  // 坐标最小是 -2^31，再减 1，int 就放不下了
    int id;          // 0 是一个基站；不是 0，就是第 id 问的一个角
    int v;           // 基站：功率。问：要加上（1），还是要减掉（-1）
} a[N * 5];
long long ans[N];

bool byY(const Node& p, const Node& q) { return p.y < q.y; }

void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    int i = l;
    long long s = 0;  // 左半边里，y 够小的基站，功率加起来是 s
    for (int j = mid + 1; j <= r; j++) {
        for (; i <= mid && a[i].y <= a[j].y; i++)
            if (a[i].id == 0) s += a[i].v;
        if (a[j].id) ans[a[j].id] += a[j].v * s;
    }
    inplace_merge(a + l, a + mid + 1, a + r + 1, byY);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1, x, y, p; i <= n; i++) {
        cin >> x >> y >> p;
        a[++cnt] = {x, y, 0, p};
    }
    for (int i = 1; i <= m; i++) {
        long long x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        a[++cnt] = {x2, y2, i, 1};
        a[++cnt] = {x1 - 1, y2, i, -1};
        a[++cnt] = {x2, y1 - 1, i, -1};
        a[++cnt] = {x1 - 1, y1 - 1, i, 1};
    }
    sort(a + 1, a + cnt + 1, [](const Node& p, const Node& q) {
        return p.x != q.x ? p.x < q.x : p.id < q.id;
    });
    cdq(1, cnt);
    for (int i = 1; i <= m; i++) cout << ans[i] << "\n";
    return 0;
}
