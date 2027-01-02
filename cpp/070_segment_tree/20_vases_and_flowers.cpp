// n 个花瓶排成一排，一开始都是空的，每个最多插一朵花。两种操作：从第 x 个开始往右，看到空的就插一朵，一共有 f 朵，插不下的扔掉，问插在最左边的和最右边的是哪两个；把第 x 个到第 y 个里的花都拿掉，问拿掉了几朵
// 对应原库：class111/Code02_VasesAndFlowers.java
// 测试链接：https://acm.hdu.edu.cn/showproblem.php?pid=4614
//
// 输入：第一行 T，有 T 组。每组第一行 n 和 m（最大都是 50000）；下面 m 行：1 x f 是插花，2 x y 是拿掉。位置从 0 开始数
// 输出：插花输出两个位置，一朵都插不进去就输出 Can not put any one.；拿掉的输出几朵。每组后面空一行
// 样例输入：
// 1
// 8 6
// 1 2 3
// 1 0 4
// 2 1 3
// 1 3 1
// 1 3 5
// 1 3 1
// 样例输出：
// 2 4
// 0 6
// 3
// 3 3
// 7 7
// Can not put any one.

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;
int n, m;
int emp[N << 2];  // 这一段有几个空的
int to[N << 2];   // 欠孩子的：0 没有欠，1 全部变空，2 全部插上花

void lazy(int i, int len, int v) {
    emp[i] = v == 1 ? len : 0;
    to[i] = v;
}

void down(int i, int l, int r) {
    if (to[i] == 0) return;
    int mid = (l + r) >> 1;
    lazy(i << 1, mid - l + 1, to[i]);
    lazy(i << 1 | 1, r - mid, to[i]);
    to[i] = 0;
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
    emp[i] = emp[i << 1] + emp[i << 1 | 1];
}

int query(int i, int l, int r, int x, int y) {
    if (x > y) return 0;
    if (x <= l && r <= y) return emp[i];
    int mid = (l + r) >> 1, ans = 0;
    down(i, l, r);
    if (x <= mid) ans += query(i << 1, l, mid, x, y);
    if (y > mid) ans += query(i << 1 | 1, mid + 1, r, x, y);
    return ans;
}

// 第 k 个空的在哪里。左边的空的够 k 个，就在左边；不够，就是右边的第 k - 左边 个。一条路走到底，不用二分
int kth(int i, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    down(i, l, r);
    if (k <= emp[i << 1]) return kth(i << 1, l, mid, k);
    return kth(i << 1 | 1, mid + 1, r, k - emp[i << 1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        lazy(1, n, 1);  // 一开始全部是空的。上一组留下的，都被这一下盖掉了
        while (m--) {
            int op, x, y;
            cin >> op >> x >> y;
            x++;  // 题目从 0 开始数，线段树从 1 开始
            if (op == 1) {
                int before = query(1, 1, n, 1, x - 1);  // x 左边有几个空的
                int rest = emp[1] - before;             // 从 x 开始，还有几个空的
                if (rest == 0) {
                    cout << "Can not put any one.\n";
                    continue;
                }
                // 从 x 开始的第 1 个空的，就是从头数的第 before + 1 个
                int s = kth(1, 1, n, before + 1), e = kth(1, 1, n, before + min(y, rest));
                change(1, 1, n, s, e, 2);  // 中间本来就有花的，再插一遍也还是有花
                cout << s - 1 << " " << e - 1 << "\n";
            } else {
                y++;
                cout << y - x + 1 - query(1, 1, n, x, y) << "\n";
                change(1, 1, n, x, y, 1);
            }
        }
        cout << "\n";
    }
    return 0;
}
