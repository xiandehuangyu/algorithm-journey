// 有 n 个数，m 次问 a、b、c、d（a < b < c < d）：选一段，开头在 a 到 b 之间，结尾在 c 到 d 之间，中位数最大是几？
// 中位数：从小到大排好，最中间的那个。有偶数个的时候，是中间两个里大的那个
// 每次的 a、b、c、d 要自己算出来：上一次的答案是 last（一开始是 0），给的四个数，
// 每个都加上 last，除以 n 取余，再从小到大排好，就是 a、b、c、d。位置从 0 开始数
// 对应原库：class158/Code03_LargestUpMedian1.java、class158/Code03_LargestUpMedian2.java
// 测试链接：https://www.luogu.com.cn/problem/P2839
//
// 输入：第一行 n（最大 20000）；后面 n 行，每行一个数，在 1 到 10^9 之间；
//       再一行 m（最大 25000）；后面 m 行，每行四个数
// 输出：每次问，打印一行
// 样例输入：
// 5
// 170337785
// 271451044
// 22430280
// 969056313
// 206452321
// 3
// 3 1 0 2
// 2 3 1 4
// 3 1 4 0
// 样例输出：
// 271451044
// 271451044
// 969056313

#include <bits/stdc++.h>
using namespace std;

const int N = 20005, T = N * 18;  // 第一棵有 2 × n 个点。以后每改一次，最多新建 16 个

struct Info {
    int sum, pre, suf;  // 这一段的和；从最左边开始的一段，和最大是几；到最右边结束的一段，和最大是几。都至少有一个数
};

// 左边一段和右边一段，接成一段
Info operator+(const Info& x, const Info& y) {
    return {x.sum + y.sum, max(x.pre, x.sum + y.pre), max(y.suf, y.sum + x.suf)};
}

pair<int, int> a[N];  // {几，第几个}，从小到大排好
int root[N];          // root[k]：第 k 小和比它大的，都是 1；比它小的，都是 -1
int ls[T], rs[T], tot;
Info t[T];

int build(int l, int r) {
    int i = ++tot;
    if (l == r) {
        t[i] = {1, 1, 1};
        return i;
    }
    int mid = (l + r) / 2;
    ls[i] = build(l, mid);
    rs[i] = build(mid + 1, r);
    t[i] = t[ls[i]] + t[rs[i]];
    return i;
}

// 第 x 个位置，从 1 改成 -1
int update(int i, int l, int r, int x) {
    int j = ++tot;
    ls[j] = ls[i], rs[j] = rs[i];
    if (l == r) {
        t[j] = {-1, -1, -1};
        return j;
    }
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = update(ls[i], l, mid, x);
    else rs[j] = update(rs[i], mid + 1, r, x);
    t[j] = t[ls[j]] + t[rs[j]];
    return j;
}

Info query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[i];
    int mid = (l + r) / 2;
    if (y <= mid) return query(ls[i], l, mid, x, y);
    if (x > mid) return query(rs[i], mid + 1, r, x, y);
    return query(ls[i], l, mid, x, y) + query(rs[i], mid + 1, r, x, y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i].first, a[i].second = i;
    sort(a + 1, a + n + 1);
    root[1] = build(1, n);
    for (int k = 2; k <= n; k++) root[k] = update(root[k - 1], 1, n, a[k - 1].second);
    cin >> m;
    int last = 0;
    while (m--) {
        int q[4];
        for (int& x : q) cin >> x, x = (x + last) % n + 1;  // 程序里的位置从 1 开始数，所以加 1
        sort(q, q + 4);
        int l = 1, r = n;  // 答案是第几小的数。最小的一定可以
        while (l < r) {
            int k = (l + r + 1) / 2;
            // b 到 c 一定要选，拆成三段：到 b 结束的，b 和 c 中间的，从 c 开始的
            int best = query(root[k], 1, n, q[0], q[1]).suf + query(root[k], 1, n, q[2], q[3]).pre;
            if (q[1] + 1 < q[2]) best += query(root[k], 1, n, q[1] + 1, q[2] - 1).sum;
            if (best >= 0) l = k;  // 有一段，中位数至少是第 k 小的，试试更大的
            else r = k - 1;
        }
        last = a[l].first;
        cout << last << "\n";
    }
    return 0;
}
