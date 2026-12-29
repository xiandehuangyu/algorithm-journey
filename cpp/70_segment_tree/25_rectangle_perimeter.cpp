// n 个长方形，边都是横的和竖的，可能叠在一起。把它们合成一个图形，边线一共有多长？中间有洞的，洞的边也要算
// 对应原库：class115/Code04_PerimeterSum1.java、class115/Code04_PerimeterSum2.java
// 测试链接：https://www.luogu.com.cn/problem/P1856
//
// 输入：第一行 n（小于 5000）；下面 n 行：x1 y1 x2 y2，左下角和右上角，都在 -10000 到 10000 之间
// 输出：边线的总长
// 样例输入：
// 3
// 1 1 4 3
// 2 2 6 6
// 5 1 7 3
// 样例输出：
// 24

#include <bits/stdc++.h>
using namespace std;

const int M = 20000, D = 10001;  // 从 -10000 到 10000，一共 20000 小段。不多，不用离散化。位置加上 D，就是从 1 开始
int n;
int cnt[M << 2], len[M << 2];

struct Line {
    int x, a, b, v;
};

// 和 24 一样，只是第 l 小段到第 r 小段，长度就是 r - l + 1
void add(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) {
        cnt[i] += v;
    } else {
        int mid = (l + r) >> 1;
        if (x <= mid) add(i << 1, l, mid, x, y, v);
        if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, v);
    }
    if (cnt[i] > 0) len[i] = r - l + 1;
    else if (l == r) len[i] = 0;
    else len[i] = len[i << 1] + len[i << 1 | 1];
}

// 竖线从左走到右，所有竖着的边一共多长。加完一次又全部去掉，线段树最后变回空的，可以接着再用
int scan(vector<Line>& e) {
    // 同一个位置，先盖上，再拿走。两个长方形正好挨着的时候，中间那条边不算；先拿走再盖上，就会多算两次
    sort(e.begin(), e.end(),
         [](const Line& p, const Line& q) { return p.x != q.x ? p.x < q.x : p.v > q.v; });
    int ans = 0;
    for (auto& c : e) {
        int before = len[1];
        add(1, 1, M, c.a + D, c.b + D - 1, c.v);
        ans += abs(len[1] - before);  // 盖住的长度变了多少，这里就露出了多长的边
    }
    return ans;
}

int main() {
    cin >> n;
    vector<Line> e, f;
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        e.push_back({x1, y1, y2, 1});
        e.push_back({x2, y1, y2, -1});
        f.push_back({y1, x1, x2, 1});  // 把 x 和 y 交换，再走一遍，就是横着的边
        f.push_back({y2, x1, x2, -1});
    }
    cout << scan(e) + scan(f) << "\n";
    return 0;
}
