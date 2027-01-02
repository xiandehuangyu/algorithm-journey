// 题目和 02 一样：一开始有 n 个数，再做 m 次操作，每次的 x 要先异或上一次的答案
// 这个文件用 FHQ Treap 来做。树的部分和 15 一模一样，只是数组开大了，main 换了
// 对应原库：class152/FollowUp1.java、class152/FollowUp2.java
// 测试链接：https://www.luogu.com.cn/problem/P6136
//
// 输入：第一行 n m（n 最大 10^5，m 最大 10^6）。第二行 n 个数。后面 m 行，每行两个数 op x
// 输出：所有 3、4、5、6 操作的答案，全部异或起来是多少
// 样例输入：
// 6 7
// 1 1 4 5 1 4
// 2 1
// 1 9
// 4 1
// 5 8
// 3 13
// 6 7
// 1 4
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

const int N = 1100005;  // 一开始的，加上后来的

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
    int n, m;
    cin >> n >> m;
    while (n--) {
        int x;
        cin >> x;
        insert(x);
    }
    int last = 0, ans = 0;
    while (m--) {
        int op, x;
        cin >> op >> x;
        x ^= last;
        if (op == 1) {
            insert(x);
        } else if (op == 2) {
            erase(x);
        } else {
            if (op == 3) last = getRank(x);
            else if (op == 4) last = getKth(x);
            else if (op == 5) last = getKth(getRank(x) - 1);
            else last = getKth(getRank(x + 1));
            ans ^= last;
        }
    }
    cout << ans << "\n";
    return 0;
}
