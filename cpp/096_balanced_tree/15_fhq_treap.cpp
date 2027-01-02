// 题目和 01 一样：维护一堆数，一共 6 种操作
// 1 x：加一个 x
// 2 x：删一个 x（有好几个，只删一个）
// 3 x：比 x 小的有几个，再加 1，叫 x 的排名
// 4 x：从小到大排好，第 x 个是谁
// 5 x：比 x 小的数里，最大的是谁（没有就打印 -2147483648）
// 6 x：比 x 大的数里，最小的是谁（没有就打印 2147483647）
// 这个文件用 FHQ Treap 来做：不转，只有两个动作，把一棵树切成两棵，把两棵树接成一棵
// 对应原库：class152/Code02_FHQTreapWithoutCount1.java、class152/Code02_FHQTreapWithoutCount2.java
// 测试链接：https://www.luogu.com.cn/problem/P3369
//
// 输入：第一行 n（最大 10^5）。后面 n 行，每行两个数 op x（|x| 最大 10^7）
// 输出：每个 3、4、5、6 操作，打印一行答案
// 样例输入：
// 10
// 1 106465
// 4 1
// 1 317721
// 1 460929
// 1 644985
// 1 84185
// 1 89851
// 6 81968
// 1 492737
// 5 493598
// 样例输出：
// 106465
// 84185
// 492737

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int key[N];        // 第 i 个点放的数。每个数自己占一个点，一样的也不合在一起
int ls[N], rs[N];  // 左孩子、右孩子是第几个点，0 表示没有
int sz[N];         // 以 i 为头的这棵树，一共有几个点
unsigned pri[N];   // 随机的号码，号码大的当头
int root, tot;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void up(int i) { sz[i] = sz[ls[i]] + sz[rs[i]] + 1; }

int newNode(int x) {
    int i = ++tot;
    key[i] = x;
    sz[i] = 1;
    pri[i] = rng();
    return i;
}

// 切：把 i 这棵树切成两棵。不超过 x 的归 l，比 x 大的归 r
void split(int i, int x, int& l, int& r) {
    if (!i) {
        l = r = 0;
        return;
    }
    if (key[i] <= x) {
        l = i;                      // 自己和左边的，都不超过 x，整个归 l
        split(rs[i], x, rs[i], r);  // 右边接着切：不超过 x 的，留下来还当 i 的右边
    } else {
        r = i;
        split(ls[i], x, l, ls[i]);
    }
    up(i);
}

// 接：把两棵树接成一棵，返回新的头。l 里面的，都要排在 r 的前面
int merge(int l, int r) {
    if (!l || !r) return l + r;
    if (pri[l] > pri[r]) {  // l 的号码大，l 当头，r 接到它的右边去
        rs[l] = merge(rs[l], r);
        up(l);
        return l;
    }
    ls[r] = merge(l, ls[r]);
    up(r);
    return r;
}

void insert(int x) {
    int l, r;
    split(root, x, l, r);
    root = merge(merge(l, newNode(x)), r);
}

void erase(int x) {
    int l, m, r;
    split(root, x, l, r);
    split(l, x - 1, l, m);    // m 里面，全是 x
    m = merge(ls[m], rs[m]);  // 不要头了，左右两边接起来，就少了一个 x。没有 x 的时候，m 是 0，还是 0
    root = merge(merge(l, m), r);
}

// 比 x 小的有几个，再加 1
int getRank(int x) {
    int i = root, c = 0;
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

// 从小到大第 k 个是谁
int getKth(int k) {
    if (k < 1) return INT_MIN;
    if (k > sz[root]) return INT_MAX;
    int i = root;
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
    while (n--) {
        int op, x;
        cin >> op >> x;
        if (op == 1) insert(x);
        else if (op == 2) erase(x);
        else if (op == 3) cout << getRank(x) << "\n";
        else if (op == 4) cout << getKth(x) << "\n";
        else if (op == 5) cout << getKth(getRank(x) - 1) << "\n";
        else cout << getKth(getRank(x + 1)) << "\n";
    }
    return 0;
}
