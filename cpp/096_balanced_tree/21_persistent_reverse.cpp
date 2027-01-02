// 维护一排数，每次操作都会多出一个新的版本。一开始是第 0 版，一个数都没有
// 第 i 次操作，在第 v 版上做，得到第 i 版。第 v 版自己不变，以后还能用
// v 1 p x：在第 p 个数的后面，插入一个 x
// v 2 p：删掉第 p 个数
// v 3 l r：把第 l 个到第 r 个倒过来
// v 4 l r：打印第 l 个到第 r 个加起来是多少
// 强制在线：p、x、l、r 都要先异或上一次 v 4 操作的答案（一开始是 0），才是真正的数
// 对应原库：class152/Code06_PersistentLiteraryTree1.java、class152/Code06_PersistentLiteraryTree2.java
// 测试链接：https://www.luogu.com.cn/problem/P5055
//
// 输入：第一行 n（最大 2 × 10^5）。后面 n 行，每行一个操作，x 的绝对值小于 10^6
// 输出：每个 v 4 操作，打印一行答案
// 样例输入：
// 10
// 0 1 0 1
// 1 1 1 2
// 2 4 1 2
// 3 1 2 0
// 4 4 2 1
// 5 3 5 7
// 6 4 5 6
// 4 1 7 1
// 8 3 4 6
// 9 4 4 1
// 样例输出：
// 3
// 4
// 5
// 10

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, M = N * 100;

int key[M], ls[M], rs[M], sz[M];
long long sum[M];  // 这棵树里面，所有数加起来
unsigned pri[M];
bool rev[M];  // 懒标记：这棵树还欠着翻一次
int head[N], tot;
int old;  // 这次操作以前，用到了第几个点。比它大的，都是这次刚抄出来的

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void up(int i) {
    sz[i] = sz[ls[i]] + sz[rs[i]] + 1;
    sum[i] = sum[ls[i]] + sum[rs[i]] + key[i];
}

int newNode(int x) {
    int i = ++tot;
    key[i] = sum[i] = x;
    sz[i] = 1;
    pri[i] = rng();
    return i;
}

int copyNode(int i) {
    if (i > old) return i;
    int j = ++tot;
    key[j] = key[i], ls[j] = ls[i], rs[j] = rs[i], sz[j] = sz[i];
    sum[j] = sum[i], pri[j] = pri[i], rev[j] = rev[i];
    return j;
}

// 孩子也要改，所以孩子也先抄一份
void down(int i) {
    if (!rev[i]) return;
    if (ls[i]) ls[i] = copyNode(ls[i]), rev[ls[i]] = !rev[ls[i]];
    if (rs[i]) rs[i] = copyNode(rs[i]), rev[rs[i]] = !rev[rs[i]];
    swap(ls[i], rs[i]);
    rev[i] = false;
}

// 前 k 个归 l，剩下的归 r
void split(int i, int k, int& l, int& r) {
    if (!i) {
        l = r = 0;
        return;
    }
    i = copyNode(i);
    down(i);
    if (sz[ls[i]] + 1 <= k) {
        l = i;
        split(rs[i], k - sz[ls[i]] - 1, rs[i], r);
    } else {
        r = i;
        split(ls[i], k, l, ls[i]);
    }
    up(i);
}

int merge(int l, int r) {
    if (!l || !r) return l + r;
    if (pri[l] > pri[r]) {
        l = copyNode(l);
        down(l);
        rs[l] = merge(rs[l], r);
        up(l);
        return l;
    }
    r = copyNode(r);
    down(r);
    ls[r] = merge(l, ls[r]);
    up(r);
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    long long last = 0;
    for (int i = 1; i <= n; i++) {
        int v, op, l, m, r;
        long long x, y;
        cin >> v >> op >> x;
        x ^= last;
        old = tot;
        if (op != 2) cin >> y, y ^= last;
        if (op == 1) {
            split(head[v], x, l, r);
            head[i] = merge(merge(l, newNode(y)), r);
        } else if (op == 2) {
            split(head[v], x, l, r);
            split(l, x - 1, l, m);  // m：第 x 个
            head[i] = merge(l, r);
        } else {
            split(head[v], y, l, r);
            split(l, x - 1, l, m);  // m：第 x 个到第 y 个
            if (op == 3) {
                rev[m] = !rev[m];  // m 的头是刚抄出来的，可以直接改
                head[i] = merge(merge(l, m), r);
            } else {
                last = sum[m];
                cout << last << "\n";
                head[i] = head[v];  // 切的时候改的都是抄出来的，第 v 版没有变
            }
        }
    }
    return 0;
}
