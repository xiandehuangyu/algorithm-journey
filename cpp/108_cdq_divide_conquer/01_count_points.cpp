// 平面上有 n 棵树，问 m 次：一个矩形里有几棵树，站在边上的也算
// 对应原库：class170/Code03_GardenerTrouble1.java、class170/Code03_GardenerTrouble2.java
// 测试链接：https://www.luogu.com.cn/problem/P2163
//
// 输入：第一行 n、m（最大都是 50 万，n 可能是 0）；后面 n 行，每行 x、y，一棵树的位置，可能有几棵在同一个地方；
//       再后面 m 行，每行 a、b、c、d：问 x 在 a 到 c 之间、y 在 b 到 d 之间的树有几棵。坐标在 0 到 10^7 之间
// 输出：每问一行，有几棵
// 样例输入：
// 3 1
// 0 0
// 0 1
// 1 0
// 0 0 1 1
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

int n, m, cnt;
struct Node {
    int x, y;
    int id;  // 0 是一棵树；不是 0，就是第 id 问的一个角
    int v;   // 这个角数出来的，是要加上（1），还是要减掉（-1）
} a[N * 5];
int ans[N];

bool byY(const Node& p, const Node& q) { return p.y < q.y; }

// 进来的时候，a[l] 到 a[r] 按 x 排着；出去的时候，变成按 y 排着
void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    // 左半边的 x，都不超过右半边的。所以左半边的树，给右半边的问，只要再看 y
    int i = l, c = 0;  // 左半边里，y 够小的树，现在有 c 棵
    for (int j = mid + 1; j <= r; j++) {
        while (i <= mid && a[i].y <= a[j].y) c += a[i++].id == 0;
        if (a[j].id) ans[a[j].id] += a[j].v * c;
    }
    inplace_merge(a + l, a + mid + 1, a + r + 1, byY);  // 两段各自排好的，合成一段
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1, x, y; i <= n; i++) {
        cin >> x >> y;
        a[++cnt] = {x, y, 0, 0};
    }
    for (int i = 1, x1, y1, x2, y2; i <= m; i++) {
        cin >> x1 >> y1 >> x2 >> y2;
        // 一个矩形，拆成四个"左下角"：两个加上，两个减掉
        a[++cnt] = {x2, y2, i, 1};
        a[++cnt] = {x1 - 1, y2, i, -1};
        a[++cnt] = {x2, y1 - 1, i, -1};
        a[++cnt] = {x1 - 1, y1 - 1, i, 1};
    }
    // x 一样的，树要排在问的前面：站在边上的树也算
    sort(a + 1, a + cnt + 1, [](const Node& p, const Node& q) {
        return p.x != q.x ? p.x < q.x : p.id < q.id;
    });
    cdq(1, cnt);
    for (int i = 1; i <= m; i++) cout << ans[i] << "\n";
    return 0;
}
