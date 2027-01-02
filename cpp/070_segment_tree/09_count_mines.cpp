// n 个格子，一开始没有地雷。两种操作：第 x 格到第 y 格，都放上一种新的地雷；问第 x 格到第 y 格，一共有几种地雷
// 对应原库：class112/Code02_Bombs.java
// 测试链接：https://www.luogu.com.cn/problem/P2184
//
// 输入：第一行 n 和 m（最大都是 100000）；下面 m 行：1 x y 是放，2 x y 是问
// 输出：每次问，输出一行
// 样例输入：
// 8 6
// 1 1 3
// 1 2 6
// 1 5 8
// 2 4 5
// 2 7 8
// 2 1 4
// 样例输出：
// 2
// 1
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, m;
int cnt[2][N << 2];  // cnt[0]：这一段里有几个左头；cnt[1]：有几个右头

// 第 x 格多了一个左头（k = 0），或者右头（k = 1）。只改一格，一直走到底就行，不用欠账
void add(int k, int i, int l, int r, int x) {
    cnt[k][i]++;  // 走过的每一段都包着 x，都多一个
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (x <= mid) add(k, i << 1, l, mid, x);
    else add(k, i << 1 | 1, mid + 1, r, x);
}

int query(int k, int i, int l, int r, int x, int y) {
    if (x > y) return 0;
    if (x <= l && r <= y) return cnt[k][i];
    int mid = (l + r) >> 1, ans = 0;
    if (x <= mid) ans += query(k, i << 1, l, mid, x, y);
    if (y > mid) ans += query(k, i << 1 | 1, mid + 1, r, x, y);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) {
            add(0, 1, 1, n, x);
            add(1, 1, 1, n, y);
        } else {
            // 左头不超过 y 的，都已经开始了；其中右头比 x 小的，在 x 之前就结束了，碰不到，去掉
            cout << query(0, 1, 1, n, 1, y) - query(1, 1, 1, n, 1, x - 1) << "\n";
        }
    }
    return 0;
}
