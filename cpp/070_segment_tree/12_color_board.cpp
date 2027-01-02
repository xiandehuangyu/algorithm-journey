// 一排 n 个格子，一开始都是 1 号颜色。两种操作：第 x 格到第 y 格都涂成颜色 c；问第 x 格到第 y 格，一共有几种颜色
// 对应原库：class112/ExtraQuestion.java
// 测试链接：https://www.luogu.com.cn/problem/P1558
//
// 输入：第一行 n、颜色的种数（最多 30）、操作的次数 m（n 和 m 最大都是 100000）；下面 m 行：C x y c 是涂，P x y 是问。x 可能比 y 大，要交换
// 输出：每次问，输出一行
// 样例输入：
// 8 3 5
// C 1 3 2
// P 1 8
// C 6 5 3
// P 2 6
// P 5 6
// 样例输出：
// 2
// 3
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, k, m;
int have[N << 2];  // 这一段有哪些颜色。第 c 位是 1，就是有颜色 c
int to[N << 2];    // 欠孩子的：全部涂成 to，也写成一个 1 的样子。所以一定不是 0，0 就表示没有欠

void up(int i) {
    have[i] = have[i << 1] | have[i << 1 | 1];  // 左边有的，右边有的，合在一起
}

void lazy(int i, int v) {
    have[i] = to[i] = v;
}

void down(int i) {
    if (to[i] == 0) return;
    lazy(i << 1, to[i]);
    lazy(i << 1 | 1, to[i]);
    to[i] = 0;
}

void change(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) {
        lazy(i, v);
        return;
    }
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) change(i << 1, l, mid, x, y, v);
    if (y > mid) change(i << 1 | 1, mid + 1, r, x, y, v);
    up(i);
}

int query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return have[i];
    int mid = (l + r) >> 1, ans = 0;
    down(i);
    if (x <= mid) ans |= query(i << 1, l, mid, x, y);
    if (y > mid) ans |= query(i << 1 | 1, mid + 1, r, x, y);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k >> m;
    lazy(1, 1 << 1);  // 一开始都是 1 号颜色，就当作先整个涂了一遍，不用建树
    while (m--) {
        char op;
        int x, y, c;
        cin >> op >> x >> y;
        if (x > y) swap(x, y);
        if (op == 'C') {
            cin >> c;
            change(1, 1, n, x, y, 1 << c);
        } else {
            cout << __builtin_popcount(query(1, 1, n, x, y)) << "\n";  // 有几个 1，就是有几种
        }
    }
    return 0;
}
