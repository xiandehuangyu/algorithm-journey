// 一排 n 个数，一开始都是 0。有 q 个操作，每个是 l r x：第 l 个到第 r 个，每个都加 x
// 随便挑几个操作来做，每个最多做一次。做完以后，这一排里最大的数，可能是几？
// 把 1 到 n 里可能的数，从小到大都打印出来
// 对应原库：class167/Code03_AdditionOnSegments1.java、class167/Code03_AdditionOnSegments2.java
// 测试链接：https://www.luogu.com.cn/problem/CF981E
//
// 输入：第一行 n、q（最大都是 1 万）；下面 q 行，每行 l r x，x 在 1 到 n 之间
// 输出：第一行，有几个；第二行，从小到大打印
// 样例输入：
// 4 3
// 1 3 1
// 2 4 2
// 3 4 4
// 样例输出：
// 4
// 1 2 3 4

#include <bits/stdc++.h>
using namespace std;

const int N = 10005;

int n, q;
vector<int> g[N << 2];  // g[i]：第 i 格管的位置，全都能加上的那些 x
bitset<N> ans;

void add(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) {
        g[i].push_back(v);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) add(i << 1, l, mid, x, y, v);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, v);
}

// d 的第 j 位是 1，就是一路上遇到的 x 里挑几个，加起来能正好是 j。比 n 大的不用管，移出去就没有了
void go(int i, int l, int r, bitset<N> d) {
    for (int x : g[i]) d |= d << x;  // 不加 x，加 x，两种放在一起
    if (l == r) {
        ans |= d;  // 能盖住位置 l 的操作，一路上都遇到了
        return;
    }
    int mid = (l + r) >> 1;
    go(i << 1, l, mid, d);
    go(i << 1 | 1, mid + 1, r, d);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    while (q--) {
        int l, r, x;
        cin >> l >> r >> x;
        add(1, 1, n, l, r, x);
    }
    bitset<N> d;
    d[0] = 1;  // 一个都不加，就是 0
    go(1, 1, n, d);
    vector<int> a;
    for (int i = 1; i <= n; i++)
        if (ans[i]) a.push_back(i);
    cout << a.size() << "\n";
    for (int x : a) cout << x << " ";
    cout << "\n";
    return 0;
}
