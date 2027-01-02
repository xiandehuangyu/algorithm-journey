// n 盏灯，一开始全部关着。两种操作：第 x 盏到第 y 盏，开着的关上，关着的打开；问第 x 盏到第 y 盏，有几盏开着
// 对应原库：class112/Code01_Switch.java
// 测试链接：https://www.luogu.com.cn/problem/P3870
//
// 输入：第一行 n 和 m（最大都是 100000）；下面 m 行：0 x y 是开关，1 x y 是问
// 输出：每次问，输出一行
// 样例输入：
// 8 5
// 0 1 6
// 0 3 8
// 1 1 8
// 0 4 4
// 1 3 5
// 样例输出：
// 4
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, m;
int on[N << 2];     // 这一段开着几盏
bool flip[N << 2];  // 欠孩子的：要不要全部按一遍开关。按两遍等于没有按，所以只要记"要"还是"不要"

void up(int i) {
    on[i] = on[i << 1] + on[i << 1 | 1];
}

// 整段都按一遍：原来开着几盏，现在就关着几盏
void lazy(int i, int len) {
    on[i] = len - on[i];
    flip[i] = !flip[i];
}

void down(int i, int l, int r) {
    if (!flip[i]) return;
    int mid = (l + r) >> 1;
    lazy(i << 1, mid - l + 1);
    lazy(i << 1 | 1, r - mid);
    flip[i] = false;
}

void press(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) {
        lazy(i, r - l + 1);
        return;
    }
    int mid = (l + r) >> 1;
    down(i, l, r);
    if (x <= mid) press(i << 1, l, mid, x, y);
    if (y > mid) press(i << 1 | 1, mid + 1, r, x, y);
    up(i);
}

int query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return on[i];
    int mid = (l + r) >> 1, ans = 0;
    down(i, l, r);
    if (x <= mid) ans += query(i << 1, l, mid, x, y);
    if (y > mid) ans += query(i << 1 | 1, mid + 1, r, x, y);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;  // 一开始全部关着，每一格都是 0，不用建树
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 0) press(1, 1, n, x, y);
        else cout << query(1, 1, n, x, y) << "\n";
    }
    return 0;
}
