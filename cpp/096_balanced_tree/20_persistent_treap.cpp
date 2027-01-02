// 维护一堆数，每次操作都会多出一个新的版本。一开始是第 0 版，一个数都没有
// 第 i 次操作：v op x，在第 v 版上做一次操作，得到第 i 版。第 v 版自己不变，以后还能用
// op = 1：加一个 x
// op = 2：删一个 x。有好几个就只删一个，没有就什么都不做
// op = 3：x 排第几，也就是比 x 小的有几个，再加 1
// op = 4：从小到大排好，第 x 个是谁
// op = 5：比 x 小的里面，最大的是谁。没有就打印 -2^31 + 1
// op = 6：比 x 大的里面，最小的是谁。没有就打印 2^31 - 1
// 对应原库：class152/Code05_PersistentFHQTreap1.java、class152/Code05_PersistentFHQTreap2.java
// 测试链接：https://www.luogu.com.cn/problem/P3835
//
// 输入：第一行 n（最大 5 × 10^5）。后面 n 行，每行 v op x，-10^9 <= x <= 10^9
// 输出：每个 3～6 的操作，打印一行答案
// 样例输入：
// 10
// 0 1 9
// 1 1 3
// 1 1 10
// 2 4 2
// 3 3 9
// 3 1 2
// 6 4 1
// 6 2 9
// 8 6 3
// 4 5 8
// 样例输出：
// 9
// 1
// 2
// 10
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, M = N * 64;  // M：一共用到几个点。改一次，要抄几十个

int key[M], ls[M], rs[M], sz[M];
unsigned pri[M];
int head[N], tot;  // head[i]：第 i 版的头是哪个点
int old;           // 这次操作以前，用到了第几个点。比它大的，都是这次刚抄出来的

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void up(int i) { sz[i] = sz[ls[i]] + sz[rs[i]] + 1; }

int newNode(int x) {
    int i = ++tot;
    key[i] = x;
    sz[i] = 1;
    pri[i] = rng();
    return i;
}

// 抄一份，左右孩子还是原来的那两个
int copyNode(int i) {
    if (i > old) return i;  // 这次刚抄出来的，别的版本都没有用到，直接改就行
    int j = ++tot;
    key[j] = key[i], ls[j] = ls[i], rs[j] = rs[i], sz[j] = sz[i], pri[j] = pri[i];
    return j;
}

// 切。和 15 比，只多了抄的那一句：要改 i，就先抄一份，改抄出来的
void split(int i, int x, int& l, int& r) {
    if (!i) {
        l = r = 0;
        return;
    }
    i = copyNode(i);
    if (key[i] <= x) {
        l = i;
        split(rs[i], x, rs[i], r);
    } else {
        r = i;
        split(ls[i], x, l, ls[i]);
    }
    up(i);
}

// 接。谁当头，就改谁，所以也要先抄一份
int merge(int l, int r) {
    if (!l || !r) return l + r;
    if (pri[l] > pri[r]) {
        l = copyNode(l);
        rs[l] = merge(rs[l], r);
        up(l);
        return l;
    }
    r = copyNode(r);
    ls[r] = merge(l, ls[r]);
    up(r);
    return r;
}

// 在头是 i 的这一版上，加一个 x，返回新的头
int insert(int i, int x) {
    int l, r;
    split(i, x, l, r);
    return merge(merge(l, newNode(x)), r);
}

int erase(int i, int x) {
    int l, m, r;
    split(i, x, l, r);
    split(l, x - 1, l, m);
    m = merge(ls[m], rs[m]);
    return merge(merge(l, m), r);
}

int getRank(int i, int x) {
    int c = 0;
    while (i) {
        if (key[i] < x) {
            c += sz[ls[i]] + 1;
            i = rs[i];
        } else {
            i = ls[i];
        }
    }
    return c + 1;
}

int getKth(int i, int k) {
    if (k < 1) return -INT_MAX;  // 就是 -2^31 + 1
    if (k > sz[i]) return INT_MAX;
    while (true) {
        if (k <= sz[ls[i]]) i = ls[i];
        else if (k == sz[ls[i]] + 1) return key[i];
        else k -= sz[ls[i]] + 1, i = rs[i];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int v, op, x;
        cin >> v >> op >> x;
        int h = head[v];
        old = tot;
        head[i] = h;  // 只是问一问的，新的版本和第 v 版用同一个头
        if (op == 1) head[i] = insert(h, x);
        else if (op == 2) head[i] = erase(h, x);
        else if (op == 3) cout << getRank(h, x) << "\n";
        else if (op == 4) cout << getKth(h, x) << "\n";
        else if (op == 5) cout << getKth(h, getRank(h, x) - 1) << "\n";
        else cout << getKth(h, getRank(h, x + 1)) << "\n";
    }
    return 0;
}
