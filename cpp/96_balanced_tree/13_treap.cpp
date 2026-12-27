// 题目和 01 一样：维护一堆数，一共 6 种操作
// 1 x：加一个 x
// 2 x：删一个 x（有好几个，只删一个）
// 3 x：比 x 小的有几个，再加 1，叫 x 的排名
// 4 x：从小到大排好，第 x 个是谁
// 5 x：比 x 小的数里，最大的是谁（没有就打印 -2147483648）
// 6 x：比 x 大的数里，最小的是谁（没有就打印 2147483647）
// 这个文件用 Treap 来做：每个点发一个随机的号码，号码大的当头
// 对应原库：class151/Code02_Treap1.java、class151/Code02_Treap2.java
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

int key[N], cnt[N];  // key[i]：第 i 个点放的数；cnt[i]：这个数有几个
int ls[N], rs[N];    // 左孩子、右孩子是第几个点，0 表示没有
int sz[N];           // 以 i 为头的这棵树，一共有几个数
unsigned pri[N];     // 第 i 个点的号码，随机的。规定：头的号码，比两个孩子都大
int root, tot;       // root：整棵树的头；tot：用到第几个点了

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void up(int i) { sz[i] = sz[ls[i]] + sz[rs[i]] + cnt[i]; }

// 右转：左孩子升上去当头，i 降下来。i 前面有 &，所以改了 i，父亲那里也就接好了
void rotateRight(int& i) {
    int l = ls[i];
    ls[i] = rs[l];
    rs[l] = i;
    up(i);
    up(l);
    i = l;
}

void rotateLeft(int& i) {
    int r = rs[i];
    rs[i] = ls[r];
    ls[r] = i;
    up(i);
    up(r);
    i = r;
}

// 按大小找到位置放下，回来的时候，孩子的号码比我大，就让它升上来
void insert(int& i, int x) {
    if (!i) {
        i = ++tot;
        key[i] = x;
        cnt[i] = sz[i] = 1;
        pri[i] = rng();
        return;
    }
    if (x == key[i]) {
        cnt[i]++;
    } else if (x < key[i]) {
        insert(ls[i], x);
        if (pri[ls[i]] > pri[i]) rotateRight(i);
    } else {
        insert(rs[i], x);
        if (pri[rs[i]] > pri[i]) rotateLeft(i);
    }
    up(i);
}

// 要拿掉的点，一直往下转，转到最多只有一个孩子，就能直接拿掉了
void erase(int& i, int x) {
    if (!i) return;  // 没有 x，不用删
    if (x < key[i]) erase(ls[i], x);
    else if (x > key[i]) erase(rs[i], x);
    else if (cnt[i] > 1) cnt[i]--;
    else if (!ls[i] || !rs[i]) {
        i = ls[i] + rs[i];  // 孩子顶上来，没有孩子就是 0
        return;
    } else if (pri[ls[i]] > pri[rs[i]]) {
        rotateRight(i);   // 左孩子的号码大，让它升上来
        erase(rs[i], x);  // x 被转到右边去了
    } else {
        rotateLeft(i);
        erase(ls[i], x);
    }
    up(i);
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

// 从小到大第 k 个是谁
int getKth(int k) {
    if (k < 1) return INT_MIN;
    if (k > sz[root]) return INT_MAX;
    int i = root;
    while (true) {
        if (k <= sz[ls[i]]) i = ls[i];
        else if (k <= sz[ls[i]] + cnt[i]) return key[i];
        else k -= sz[ls[i]] + cnt[i], i = rs[i];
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
        if (op == 1) insert(root, x);
        else if (op == 2) erase(root, x);
        else if (op == 3) cout << getRank(x) << "\n";
        else if (op == 4) cout << getKth(x) << "\n";
        else if (op == 5) cout << getKth(getRank(x) - 1) << "\n";
        else cout << getKth(getRank(x + 1)) << "\n";
    }
    return 0;
}
