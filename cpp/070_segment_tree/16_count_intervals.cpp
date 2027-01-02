// 数轴上有 1 到 10^9 这些整数。两种操作：把 l 到 r 都标记上；问一共标记了几个数。标记了就不会再去掉
// 对应原库：class114/Code02_CountIntervals.java
// 测试链接：https://leetcode.cn/problems/count-integers-in-intervals/
//
// 输入：第一行 m（最大 100000）；下面 m 行：1 l r 是标记，2 是问
// 输出：每次问，输出一行
// 样例输入：
// 5
// 1 2 3
// 1 7 10
// 2
// 1 5 8
// 2
// 样例输出：
// 6
// 8

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
class CountIntervals {
    static const int M = 1000000000;
    struct Node {
        int L = 0, R = 0, sum = 0;  // 左孩子、右孩子是第几格；这一段标记了几个
    };
    vector<Node> t;  // 第 0 格不用。没有孩子的时候编号是 0，读到的 sum 也是 0，正好

    void cover(int i, int l, int r, int x, int y) {
        // 已经全部标记过了，马上回去。因为不会再去掉，所以不管以后怎么标，它都是满的，
        // 也就不用欠账：下面的格子就算是旧的，也不会再去看了
        if (t[i].sum == r - l + 1) return;
        if (x <= l && r <= y) {
            t[i].sum = r - l + 1;
            return;
        }
        int mid = (l + r) >> 1;
        if (x <= mid) {
            if (!t[i].L) {
                t[i].L = t.size();
                t.push_back({});
            }
            cover(t[i].L, l, mid, x, y);
        }
        if (y > mid) {
            if (!t[i].R) {
                t[i].R = t.size();
                t.push_back({});
            }
            cover(t[i].R, mid + 1, r, x, y);
        }
        t[i].sum = t[t[i].L].sum + t[t[i].R].sum;
    }

public:
    CountIntervals() : t(2) {}  // 第 0 格不用，第 1 格管着 1 到 10^9

    void add(int l, int r) { cover(1, 1, M, l, r); }

    int count() { return t[1].sum; }
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m;
    cin >> m;
    CountIntervals a;
    while (m--) {
        int op, l, r;
        cin >> op;
        if (op == 1) {
            cin >> l >> r;
            a.add(l, r);
        } else {
            cout << a.count() << "\n";
        }
    }
    return 0;
}
