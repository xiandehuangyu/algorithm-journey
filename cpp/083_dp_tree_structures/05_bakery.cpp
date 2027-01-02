// n 个蛋糕排成一排，按顺序装进 k 个盒子，每个盒子装连着的一段。一个盒子的价值，是里面有几种蛋糕。价值加起来最大是多少
// 对应原库：class131/Code05_TheBakery.java
// 测试链接：https://www.luogu.com.cn/problem/CF833B
//
// 输入：第一行 n k；第二行 n 个数，每个蛋糕是哪一种，1 到 n。n 最大 35000，k 最大 50
// 输出：最大是多少
// 样例输入：
// 7 2
// 1 3 3 1 4 4 4
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 35005;
int n, k, a[N];
int f[N];     // f[i]：前 i 个蛋糕，装进前面的盒子里，最大是多少
int last[N];  // last[c]：第 c 种蛋糕，上一次出现在第几个
// 线段树，管着 j = 0 到 n。第 j 格是：前面的盒子装前 j 个，这个盒子从第 j + 1 个装到第 i 个，一共多少
int mx[N << 2], tag[N << 2];

void lazy(int i, int v) {
    mx[i] += v;
    tag[i] += v;
}

void down(int i) {
    if (tag[i] == 0) return;
    lazy(i << 1, tag[i]);
    lazy(i << 1 | 1, tag[i]);
    tag[i] = 0;
}

void build(int i, int l, int r) {
    tag[i] = 0;  // 每个盒子都重新建一次，欠的账要清掉
    if (l == r) {
        mx[i] = f[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    mx[i] = max(mx[i << 1], mx[i << 1 | 1]);
}

void add(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) {
        lazy(i, v);
        return;
    }
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) add(i << 1, l, mid, x, y, v);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, v);
    mx[i] = max(mx[i << 1], mx[i << 1 | 1]);
}

int query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return mx[i];
    int mid = (l + r) >> 1, v = 0;
    down(i);
    if (x <= mid) v = max(v, query(i << 1, l, mid, x, y));
    if (y > mid) v = max(v, query(i << 1 | 1, mid + 1, r, x, y));
    return v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> a[i];
    while (k--) {
        build(1, 0, n);  // 用前面的盒子的 f
        fill(last + 1, last + n + 1, 0);
        for (int i = 1; i <= n; i++) {
            // 这个盒子的右边，多装了第 i 个。上一个一样的在 last[a[i]]
            // 从它的右边开始装，也就是 j 从 last[a[i]] 到 i - 1，才会多一种
            add(1, 0, n, last[a[i]], i - 1, 1);
            last[a[i]] = i;
            f[i] = query(1, 0, n, 0, i - 1);
        }
    }
    cout << f[n] << "\n";
    return 0;
}
