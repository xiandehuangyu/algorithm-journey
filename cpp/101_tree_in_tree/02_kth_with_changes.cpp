// 有 n 个数，m 次操作：改掉一个数；或者问第 l 个到第 r 个里面，第 k 小的数是几
// 对应原库：class160/Code05_DynamicRankings1.java、class160/Code05_DynamicRankings2.java
// 测试链接：https://www.luogu.com.cn/problem/P2617
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数，每个数在 0 到 10^9 之间；后面 m 行，有两种：
//       Q l r k：问第 l 个到第 r 个里面，第 k 小的数
//       C x y：把第 x 个数改成 y（0 到 10^9）
// 输出：每次问，打印一行
// 样例输入：
// 5 3
// 3 2 1 4 7
// Q 1 4 3
// C 2 6
// Q 2 5 3
// 样例输出：
// 3
// 6

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, T = 25000000;

int n, m, s;                    // s：离散化以后，一共有几种数值
int a[N];                       // a[i]：第 i 个数，是第几小的数值
int root[N];                    // 外面是树状数组。第 i 格里放的不是一个数，是一棵线段树，头是 root[i]
int ls[T], rs[T], cnt[T], tot;  // 里面的线段树：cnt[i] 是这一段数值里，有几个数。0 号点是空的，下面什么都没有

// 里面的一棵树：第 x 小的数值，多了 v 个。没有的点，走到了再开
void innerAdd(int& i, int l, int r, int x, int v) {
    if (!i) i = ++tot;
    cnt[i] += v;
    if (l == r) return;
    int mid = (l + r) / 2;
    if (x <= mid) innerAdd(ls[i], l, mid, x, v);
    else innerAdd(rs[i], mid + 1, r, x, v);
}

// 第 p 个位置上，第 x 小的数值多了 v 个。管着 p 的每一格，里面的树都要改
void change(int p, int x, int v) {
    for (; p <= n; p += p & -p) innerAdd(root[p], 1, s, x, v);
}

int at[40], sg[40], num;  // 问的时候要用到的几棵树：现在走到了哪个点，是加还是减

// 前 p 个数，要用到哪几棵树
void pick(int p, int v) {
    for (; p; p -= p & -p) at[num] = root[p], sg[num++] = v;
}

// 选出来的这些树，该加的加、该减的减，第 k 小的是谁。所有的树一起往下走
int kth(int k) {
    int l = 1, r = s;
    while (l < r) {
        int mid = (l + r) / 2, c = 0;
        for (int i = 0; i < num; i++) c += sg[i] * cnt[ls[at[i]]];  // 小的那一半数值里，一共有几个
        if (k <= c) {
            for (int i = 0; i < num; i++) at[i] = ls[at[i]];
            r = mid;
        } else {
            for (int i = 0; i < num; i++) at[i] = rs[at[i]];
            k -= c, l = mid + 1;  // 小的那一半，全都比要找的小，先去掉
        }
    }
    return l;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    vector<int> b;  // 所有出现过的数，后来改成的也要算，所以要先把操作都读进来
    for (int i = 1; i <= n; i++) cin >> a[i], b.push_back(a[i]);
    vector<array<int, 4>> q(m);
    for (auto& [op, x, y, k] : q) {
        char c;
        cin >> c >> x >> y;
        op = c;
        if (op == 'Q') cin >> k;
        else b.push_back(y);
    }
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    s = b.size();
    auto id = [&](int x) { return int(lower_bound(b.begin(), b.end(), x) - b.begin()) + 1; };
    for (int i = 1; i <= n; i++) a[i] = id(a[i]), change(i, a[i], 1);
    for (auto [op, x, y, k] : q) {
        if (op == 'Q') {
            num = 0;
            pick(y, 1), pick(x - 1, -1);  // 前 y 个，减去前 x - 1 个
            cout << b[kth(k) - 1] << "\n";
        } else {
            change(x, a[x], -1);  // 先把旧的拿走，再放新的
            a[x] = id(y);
            change(x, a[x], 1);
        }
    }
    return 0;
}
