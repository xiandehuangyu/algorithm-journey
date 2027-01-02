// n 个房子排成一排，挨着的两个有地道相连。三种操作：D x 把第 x 个房子摧毁；R 把最近一次摧毁的修好；Q x 问从第 x 个出发，能到几个房子（包括自己）
// 对应原库：class113/Code03_TunnelWarfare.java
// 测试链接：https://www.luogu.com.cn/problem/P1503
//
// 输入：第一行 n 和 m（最大都是 50000）；下面 m 行，每行一个操作
// 输出：每次问，输出一行。自己已经被摧毁了，就是 0
// 样例输入：
// 8 8
// D 3
// D 6
// Q 4
// Q 3
// R
// Q 4
// R
// Q 4
// 样例输出：
// 2
// 0
// 5
// 8

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;
int n, m;
int pre[N << 2], suf[N << 2];  // 好的房子，从左头开始连着几个；到右头为止连着几个

void up(int i, int l, int r) {
    int L = i << 1, R = i << 1 | 1, mid = (l + r) >> 1;
    pre[i] = pre[L];
    suf[i] = suf[R];
    if (pre[L] == mid - l + 1) pre[i] += pre[R];  // 左边整段都是好的，才能接到右边
    if (suf[R] == r - mid) suf[i] += suf[L];
}

void build(int i, int l, int r) {
    pre[i] = suf[i] = r - l + 1;  // 一开始都是好的
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
}

// 第 x 个房子改成 v：1 是好的，0 是坏的
void change(int i, int l, int r, int x, int v) {
    if (l == r) {
        pre[i] = suf[i] = v;
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) change(i << 1, l, mid, x, v);
    else change(i << 1 | 1, mid + 1, r, x, v);
    up(i, l, r);
}

// 从 x 往两边走，一共能到几个。来到这一格的时候，已经知道：怎么走都走不出 l 到 r
int query(int i, int l, int r, int x) {
    if (l == r) return pre[i];
    int L = i << 1, R = i << 1 | 1, mid = (l + r) >> 1;
    // x 在中间那一片里：左边的尾巴，接上右边的开头
    // 左边的尾巴是 mid - suf[L] + 1 到 mid，右边的开头是 mid + 1 到 mid + pre[R]
    if (mid - suf[L] < x && x <= mid + pre[R]) return suf[L] + pre[R];
    // 不在中间那一片里，就走不过中间，只在一边找
    if (x <= mid) return query(L, l, mid, x);
    return query(R, mid + 1, r, x);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    build(1, 1, n);
    vector<int> st;  // 摧毁的先后。最后摧毁的最先修好，正好是栈
    while (m--) {
        char op;
        int x;
        cin >> op;
        if (op == 'D') {
            cin >> x;
            st.push_back(x);
            change(1, 1, n, x, 0);
        } else if (op == 'R') {
            if (st.empty()) continue;
            change(1, 1, n, st.back(), 1);
            st.pop_back();
        } else {
            cin >> x;
            cout << query(1, 1, n, x) << "\n";
        }
    }
    return 0;
}
