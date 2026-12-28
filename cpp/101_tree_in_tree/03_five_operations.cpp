// 有 n 个数，m 次操作，一共 5 种：
// 1 l r x：第 l 个到第 r 个里面，比 x 小的有几个，再加 1，叫 x 的排名
// 2 l r k：第 l 个到第 r 个里面，第 k 小的数是几
// 3 p x：把第 p 个数改成 x
// 4 l r x：第 l 个到第 r 个里面，比 x 小的数，最大的是谁。没有就打印 -2147483647
// 5 l r x：第 l 个到第 r 个里面，比 x 大的数，最小的是谁。没有就打印 2147483647
// 对应原库：class160/Code04_IndexWithSegment1.java、class160/Code04_IndexWithSegment2.java
// 测试链接：https://www.luogu.com.cn/problem/P3380
//
// 输入：第一行 n、m（最大都是 2 × 10^5）；第二行 n 个数；后面 m 行，每行一个操作。所有的数在 0 到 10^8 之间
// 输出：1、2、4、5 操作，每次打印一行
// 样例输入：
// 9 6
// 4 2 2 1 9 4 0 1 1
// 2 1 4 3
// 3 4 10
// 2 1 4 3
// 1 2 5 9
// 4 3 9 5
// 5 2 8 5
// 样例输出：
// 2
// 4
// 3
// 4
// 9

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, T = 52000000;

int n, m, s;
int a[N];
int root[N];  // 外面是树状数组，管位置；里面是线段树，管数值。和 02 一样
int ls[T], rs[T], cnt[T], tot;

void innerAdd(int& i, int l, int r, int x, int v) {
    if (!i) i = ++tot;
    cnt[i] += v;
    if (l == r) return;
    int mid = (l + r) / 2;
    if (x <= mid) innerAdd(ls[i], l, mid, x, v);
    else innerAdd(rs[i], mid + 1, r, x, v);
}

void change(int p, int x, int v) {
    for (; p <= n; p += p & -p) innerAdd(root[p], 1, s, x, v);
}

int at[40], sg[40], num;

// 问第 x 个到第 y 个，要用到哪几棵树，是加还是减
void pick(int x, int y) {
    num = 0;
    for (int p = y; p; p -= p & -p) at[num] = root[p], sg[num++] = 1;
    for (int p = x - 1; p; p -= p & -p) at[num] = root[p], sg[num++] = -1;
}

// 选出来的这些树里，前 x 小的数值，一共有几个数
int upTo(int x) {
    if (x == 0) return 0;
    int l = 1, r = s, ans = 0;
    while (l < r) {
        int mid = (l + r) / 2;
        if (x <= mid) {
            for (int i = 0; i < num; i++) at[i] = ls[at[i]];
            r = mid;
        } else {  // 小的那一半全都要，再去大的那一半里接着数
            for (int i = 0; i < num; i++) ans += sg[i] * cnt[ls[at[i]]], at[i] = rs[at[i]];
            l = mid + 1;
        }
    }
    for (int i = 0; i < num; i++) ans += sg[i] * cnt[at[i]];
    return ans;
}

int kth(int k) {
    int l = 1, r = s;
    while (l < r) {
        int mid = (l + r) / 2, c = 0;
        for (int i = 0; i < num; i++) c += sg[i] * cnt[ls[at[i]]];
        if (k <= c) {
            for (int i = 0; i < num; i++) at[i] = ls[at[i]];
            r = mid;
        } else {
            for (int i = 0; i < num; i++) at[i] = rs[at[i]];
            k -= c, l = mid + 1;
        }
    }
    return l;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    vector<int> b;
    for (int i = 1; i <= n; i++) cin >> a[i], b.push_back(a[i]);
    vector<array<int, 4>> q(m);
    for (auto& [op, l, r, x] : q) {
        cin >> op >> l >> r;
        if (op == 3) b.push_back(r);  // 只有会放进数组的数，才要排进来。拿来问的 x 不用，省一点内存
        else cin >> x;
    }
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    s = b.size();
    // 比 x 小的数值有几种
    auto below = [&](int x) { return int(lower_bound(b.begin(), b.end(), x) - b.begin()); };
    for (int i = 1; i <= n; i++) a[i] = below(a[i]) + 1, change(i, a[i], 1);
    for (auto [op, l, r, x] : q) {
        if (op == 3) {
            change(l, a[l], -1);
            a[l] = below(r) + 1;
            change(l, a[l], 1);
            continue;
        }
        pick(l, r);
        if (op == 1) {
            cout << upTo(below(x)) + 1 << "\n";
        } else if (op == 2) {
            cout << b[kth(x) - 1] << "\n";
        } else if (op == 4) {
            int c = upTo(below(x));  // 比 x 小的有 c 个，那么第 c 小的，就是里面最大的
            pick(l, r);              // 树已经走到最下面了，要从头再选一次
            cout << (c ? b[kth(c) - 1] : -INT_MAX) << "\n";
        } else {
            int c = upTo(below(x + 1));  // 不超过 x 的有 c 个，那么第 c + 1 小的，就是比 x 大的里面最小的
            pick(l, r);
            cout << (c < r - l + 1 ? b[kth(c + 1) - 1] : INT_MAX) << "\n";
        }
    }
    return 0;
}
