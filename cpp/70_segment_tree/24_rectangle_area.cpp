// n 个长方形，边都是横的和竖的，可能叠在一起。一共盖住了多大的面积？叠在一起的地方只算一次
// 对应原库：class115/Code03_AreaSum.java
// 测试链接：https://www.luogu.com.cn/problem/P5490
//
// 输入：第一行 n（最大 100000）；下面 n 行：x1 y1 x2 y2，左下角和右上角，都在 0 到 10^9 之间
// 输出：面积，最大 10^18
// 样例输入：
// 3
// 1 1 4 3
// 2 2 6 6
// 5 1 7 3
// 样例输出：
// 23

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 200005;
int n, m, ys[N];  // ys 从小到大放着所有的上边、下边。第 i 小段，就是 ys[i] 到 ys[i + 1]
int cnt[N << 2];  // 这一整段，被几个长方形整个盖着。只记在这里，不告诉孩子
int len[N << 2];  // 这一段里，被盖住的有多长

struct Line {
    int x, y1, y2, v;  // 竖线走到 x，y1 到 y2 开始被盖（v = 1），或者不再盖（v = -1）
} e[N];

void add(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) {
        cnt[i] += v;
    } else {
        int mid = (l + r) >> 1;
        if (x <= mid) add(i << 1, l, mid, x, y, v);
        if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, v);
    }
    if (cnt[i] > 0) len[i] = ys[r + 1] - ys[l];   // 有人把整段盖着，下面怎么样都不用看
    else if (l == r) len[i] = 0;                  // 最小的一段，没有人盖
    else len[i] = len[i << 1] + len[i << 1 | 1];  // 没有人盖着整段，就看两个孩子各盖了多少
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        e[i * 2] = {x1, y1, y2, 1};
        e[i * 2 + 1] = {x2, y1, y2, -1};
        ys[i * 2 + 1] = y1;
        ys[i * 2 + 2] = y2;
    }
    n *= 2;
    sort(ys + 1, ys + n + 1);
    m = unique(ys + 1, ys + n + 1) - ys - 1;
    sort(e, e + n, [](const Line& p, const Line& q) { return p.x < q.x; });
    ll ans = 0;
    for (int i = 0; i < n; i++) {
        if (i) ans += (ll)len[1] * (e[i].x - e[i - 1].x);  // 上一条线到这一条线，中间盖住的长度没有变过
        int x = lower_bound(ys + 1, ys + m + 1, e[i].y1) - ys;
        int y = lower_bound(ys + 1, ys + m + 1, e[i].y2) - ys;
        add(1, 1, m - 1, x, y - 1, e[i].v);  // y1 是第 x 个，y2 是第 y 个，中间是第 x 小段到第 y - 1 小段
    }
    cout << ans << "\n";
    return 0;
}
