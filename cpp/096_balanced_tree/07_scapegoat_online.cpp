// 题目和 02 一样：一开始有 n 个数，再做 m 次操作，每次的 x 要先异或上一次的答案
// 这个文件用替罪羊树来做，而且一样的数不合在一起，每个数自己占一个点
// 对应原库：class150/Better1.java、class150/Better2.java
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

const int N = 1100005;
const double ALPHA = 0.7;

int key[N], ls[N], rs[N];
bool alive[N];  // 这个点还在不在。删掉的先留着，只做个记号
int sz[N];      // 以 i 为头的这棵树，有几个点还在
int root, tot;
int a[N], k;
int* bad;

void check(int& i) {
    sz[i] = sz[ls[i]] + sz[rs[i]] + alive[i];
    if (max(sz[ls[i]], sz[rs[i]]) > ALPHA * sz[i]) bad = &i;
}

void insert(int& i, int x) {
    if (!sz[i]) {  // 这里是空的，或者整棵树都删光了：一样当成空的，新来的直接占这个位置
        i = ++tot;
        key[i] = x;
        alive[i] = true;
        sz[i] = 1;
        return;
    }
    insert(x <= key[i] ? ls[i] : rs[i], x);
    check(i);
}

// 删掉第 x 小的。不能按数去找：重建以后，一样的数两边都可能有
void eraseKth(int& i, int x) {
    int l = sz[ls[i]];
    if (x <= l) eraseKth(ls[i], x);
    else if (alive[i] && x == l + 1) alive[i] = false;
    else eraseKth(rs[i], x - l - alive[i]);
    check(i);
}

void collect(int i) {
    if (!sz[i]) return;  // 删光了的，不用进去
    collect(ls[i]);
    if (alive[i]) a[++k] = i;
    collect(rs[i]);
}

int build(int l, int r) {
    if (l > r) return 0;
    int mid = (l + r) / 2, i = a[mid];
    ls[i] = build(l, mid - 1);
    rs[i] = build(mid + 1, r);
    sz[i] = r - l + 1;
    return i;
}

void rebuild() {
    if (!bad) return;
    k = 0;
    collect(*bad);
    *bad = build(1, k);
    bad = nullptr;
}

int getRank(int x) {
    int i = root, c = 0;
    while (sz[i]) {
        if (key[i] < x) {
            c += sz[ls[i]] + alive[i];
            i = rs[i];
        } else {
            i = ls[i];
        }
    }
    return c + 1;
}

int getKth(int x) {
    if (x < 1) return INT_MIN;
    if (x > sz[root]) return INT_MAX;
    int i = root;
    while (true) {
        int l = sz[ls[i]];
        if (x <= l) i = ls[i];
        else if (alive[i] && x == l + 1) return key[i];
        else x -= l + alive[i], i = rs[i];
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
        insert(root, x), rebuild();
    }
    int last = 0, ans = 0;
    while (m--) {
        int op, x;
        cin >> op >> x;
        x ^= last;
        if (op == 1) {
            insert(root, x), rebuild();
        } else if (op == 2) {
            int r = getRank(x);
            if (getKth(r) == x) eraseKth(root, r), rebuild();  // 第 r 个就是 x，说明有 x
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
