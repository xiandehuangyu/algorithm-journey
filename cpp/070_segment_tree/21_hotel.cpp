// 旅馆有 n 个房间排成一排，一开始都是空的。两种操作：来了 k 个人，要连着的 k 间空房，有很多种就选最靠左的，住进去，没有就输出 0；从第 x 间开始的 y 间，全部退房
// 对应原库：class113/Code04_Hotel.java
// 测试链接：https://www.luogu.com.cn/problem/P2894
//
// 输入：第一行 n 和 m（最大都是 50000）；下面 m 行：1 k 是来了 k 个人，2 x y 是退房
// 输出：每次来人，输出从第几间开始住
// 样例输入：
// 8 6
// 1 3
// 1 4
// 2 2 3
// 1 2
// 1 3
// 1 1
// 样例输出：
// 1
// 4
// 2
// 0
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;
int n, m;
int len[N << 2], pre[N << 2], suf[N << 2];  // 连着的空房：最长有多长；从左头开始有多长；到右头为止有多长
int to[N << 2];                             // 欠孩子的：0 没有欠，1 全部变空，2 全部住上人

void lazy(int i, int n, int v) {
    len[i] = pre[i] = suf[i] = v == 1 ? n : 0;
    to[i] = v;
}

void down(int i, int l, int r) {
    if (to[i] == 0) return;
    int mid = (l + r) >> 1;
    lazy(i << 1, mid - l + 1, to[i]);
    lazy(i << 1 | 1, r - mid, to[i]);
    to[i] = 0;
}

void up(int i, int l, int r) {
    int L = i << 1, R = i << 1 | 1, mid = (l + r) >> 1;
    len[i] = max({len[L], len[R], suf[L] + pre[R]});
    pre[i] = pre[L] == mid - l + 1 ? pre[L] + pre[R] : pre[L];
    suf[i] = suf[R] == r - mid ? suf[R] + suf[L] : suf[R];
}

void change(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) {
        lazy(i, r - l + 1, v);
        return;
    }
    int mid = (l + r) >> 1;
    down(i, l, r);
    if (x <= mid) change(i << 1, l, mid, x, y, v);
    if (y > mid) change(i << 1 | 1, mid + 1, r, x, y, v);
    up(i, l, r);
}

// 最靠左的，连着 k 间空房，从哪里开始。来到这一格的时候，已经知道这里面一定有
int leftmost(int i, int l, int r, int k) {
    if (l == r) return l;
    int L = i << 1, R = i << 1 | 1, mid = (l + r) >> 1;
    down(i, l, r);
    if (len[L] >= k) return leftmost(L, l, mid, k);     // 左边就有，不会有更靠左的了
    if (suf[L] + pre[R] >= k) return mid - suf[L] + 1;  // 跨过中间的，从左边的尾巴开始
    return leftmost(R, mid + 1, r, k);                  // 都没有，那就一定在右边
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    lazy(1, n, 1);  // 一开始全部是空的
    while (m--) {
        int op, x, y;
        cin >> op >> x;
        if (op == 1) {
            if (len[1] < x) {
                cout << 0 << "\n";
                continue;
            }
            int s = leftmost(1, 1, n, x);
            change(1, 1, n, s, s + x - 1, 2);
            cout << s << "\n";
        } else {
            cin >> y;
            change(1, 1, n, x, x + y - 1, 1);  // 超出最后一间也不要紧，线段树最多只走到 n
        }
    }
    return 0;
}
