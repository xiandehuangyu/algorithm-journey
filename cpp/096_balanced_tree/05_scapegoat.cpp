// 题目和 01 一样：维护一堆数，一共 6 种操作
// 1 x：加一个 x
// 2 x：删一个 x（有好几个，只删一个）
// 3 x：比 x 小的有几个，再加 1，叫 x 的排名
// 4 x：从小到大排好，第 x 个是谁
// 5 x：比 x 小的数里，最大的是谁（没有就打印 -2147483648）
// 6 x：比 x 大的数里，最小的是谁（没有就打印 2147483647）
// 这个文件用替罪羊树来做：哪里太歪了，就把那里拆掉，重新建一棵整整齐齐的
// 对应原库：class150/Code02_ScapeGoat1.java、class150/Code02_ScapeGoat2.java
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
const double ALPHA = 0.7;  // 有一边的点数，超过一共的 0.7 倍，就算太歪

int key[N], cnt[N];  // key[i]：第 i 个点放的数；cnt[i]：这个数有几个。删光了就是 0，点先留着
int ls[N], rs[N];    // 左孩子、右孩子是第几个点，0 表示没有
int sz[N], num[N];   // 以 i 为头的这棵树，sz[i]：一共有几个数；num[i]：有几个点是有数的
int root, tot;       // root：整棵树的头；tot：用到第几个点了
int a[N], k;         // 重建的时候，把有数的点从小到大收集到 a[1]～a[k]
int* bad;            // 太歪的地方在哪里。有好几处，记最上面的

void up(int i) {
    sz[i] = sz[ls[i]] + sz[rs[i]] + cnt[i];
    num[i] = num[ls[i]] + num[rs[i]] + (cnt[i] > 0);
}

// i 的下面变过了：重新算一遍，看歪不歪
// i 前面有 &，它就是父亲的 ls 或者 rs（或者 root）本身。记下来，等一下把新的头直接写进去
void check(int& i) {
    up(i);
    if (max(num[ls[i]], num[rs[i]]) > ALPHA * num[i]) bad = &i;  // 从下往上看，后记的更靠上
}

void insert(int& i, int x) {
    if (!i) {
        i = ++tot;
        key[i] = x;
        cnt[i] = sz[i] = num[i] = 1;
        return;
    }
    if (x < key[i]) insert(ls[i], x);
    else if (x > key[i]) insert(rs[i], x);
    else cnt[i]++;
    check(i);
}

void erase(int& i, int x) {
    if (!i) return;  // 没有 x，不用删
    if (x < key[i]) erase(ls[i], x);
    else if (x > key[i]) erase(rs[i], x);
    else if (cnt[i]) cnt[i]--;  // 只减个数，点不拆，等重建的时候再扔掉
    check(i);
}

// 左、自己、右，走出来就是从小到大。没有数的点不要了
void collect(int i) {
    if (!i) return;
    collect(ls[i]);
    if (cnt[i]) a[++k] = i;
    collect(rs[i]);
}

// 用 a[l]～a[r] 建一棵树：最中间的当头，左边一半、右边一半，各自再建
int build(int l, int r) {
    if (l > r) return 0;
    int mid = (l + r) / 2, i = a[mid];
    ls[i] = build(l, mid - 1);
    rs[i] = build(mid + 1, r);
    up(i);
    return i;
}

// 加完、删完以后，有太歪的地方就重建
void rebuild() {
    if (!bad) return;
    k = 0;
    collect(*bad);
    *bad = build(1, k);
    bad = nullptr;
}

// 比 x 小的有几个，再加 1
int getRank(int x) {
    int i = root, c = 0;
    while (i) {
        if (key[i] < x) {
            c += sz[ls[i]] + cnt[i];
            i = rs[i];
        } else {
            i = ls[i];
        }
    }
    return c + 1;
}

// 从小到大第 x 个是谁
int getKth(int x) {
    if (x < 1) return INT_MIN;
    if (x > sz[root]) return INT_MAX;
    int i = root;
    while (true) {
        if (x <= sz[ls[i]]) i = ls[i];
        else if (x <= sz[ls[i]] + cnt[i]) return key[i];
        else x -= sz[ls[i]] + cnt[i], i = rs[i];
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
        if (op == 1) insert(root, x), rebuild();
        else if (op == 2) erase(root, x), rebuild();
        else if (op == 3) cout << getRank(x) << "\n";
        else if (op == 4) cout << getKth(x) << "\n";
        else if (op == 5) cout << getKth(getRank(x) - 1) << "\n";
        else cout << getKth(getRank(x + 1)) << "\n";
    }
    return 0;
}
