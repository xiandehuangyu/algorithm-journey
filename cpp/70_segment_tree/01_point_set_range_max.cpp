// n 个学生的成绩。两种操作：问第 x 个到第 y 个里，最高是多少；第 x 个的成绩如果比 v 低，就改成 v
// 对应原库：class110 的讲义（原库没有这个的代码）
// 测试链接：https://www.luogu.com.cn/problem/P1531
//
// 输入：第一行 n 和 m（最大都是 200000）；第二行 n 个成绩，都是正数；下面 m 行：Q x y 是问，U x v 是改
// 输出：每次问，输出一行
// 样例输入：
// 8 4
// 5 3 7 2 6 1 8 4
// Q 2 7
// U 4 9
// Q 2 7
// Q 5 8
// 样例输出：
// 8
// 9
// 8

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
int n, m, a[N];
int mx[N << 2];  // mx[i]：第 i 格管的那一段里，最大的数。数组要开 4 倍，为什么见 32

// 两个孩子都是对的，自己就是大的那个
void up(int i) {
    mx[i] = max(mx[i << 1], mx[i << 1 | 1]);
}

// 第 i 格管着第 l 个到第 r 个。这三个数总是一起传下去，所以不用另外存每一格管哪里
void build(int i, int l, int r) {
    if (l == r) {
        mx[i] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);  // 孩子先算好，才轮到自己
}

// 第 x 个数，和 v 比，留下大的
void change(int i, int l, int r, int x, int v) {
    if (l == r) {
        mx[i] = max(mx[i], v);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) change(i << 1, l, mid, x, v);
    else change(i << 1 | 1, mid + 1, r, x, v);
    up(i);  // 走过的每一格都管着 x，回来的路上全部重新算一遍
}

// 第 x 个到第 y 个里，最大的数
int query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return mx[i];  // 这一段整个都要，直接拿走，不用再往下
    int mid = (l + r) >> 1, ans = 0;
    if (x <= mid) ans = max(ans, query(i << 1, l, mid, x, y));         // 左边有要的
    if (y > mid) ans = max(ans, query(i << 1 | 1, mid + 1, r, x, y));  // 右边有要的
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    build(1, 1, n);
    while (m--) {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'U') change(1, 1, n, x, y);
        else cout << query(1, 1, n, x, y) << "\n";
    }
    return 0;
}
