// 维护一堆数，可以有一样的，一开始是空的。一共 6 种操作：
// 1 x：加一个 x
// 2 x：删一个 x（有好几个，只删一个）
// 3 x：比 x 小的有几个，再加 1，叫 x 的排名
// 4 x：从小到大排好，第 x 个是谁
// 5 x：比 x 小的数里，最大的是谁（没有就打印 -2147483648）
// 6 x：比 x 大的数里，最小的是谁（没有就打印 2147483647）
// 这个文件用 AVL 树来做：哪里左右两边差了 2 层，就在哪里转一下
// 对应原库：class148/Code01_AVL1.java、class148/Code01_AVL2.java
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
int sz[N], h[N];     // 以 i 为头的这棵树，sz[i]：一共有几个数；h[i]：有几层
int root, tot;       // root：整棵树的头；tot：用到第几个点了

// 孩子变了，自己的 sz 和 h 要重新算
void up(int i) {
    sz[i] = sz[ls[i]] + sz[rs[i]] + cnt[i];
    h[i] = max(h[ls[i]], h[rs[i]]) + 1;
}

// 右转：左孩子 l 升上去当头，i 降下来当它的右孩子。l 原来的右边，接到 i 的左边
int rotateRight(int i) {
    int l = ls[i];
    ls[i] = rs[l];
    rs[l] = i;
    up(i);  // i 现在在下面，要先算
    up(l);
    return l;
}

// 左转：反过来，右孩子 r 升上去
int rotateLeft(int i) {
    int r = rs[i];
    rs[i] = ls[r];
    ls[r] = i;
    up(i);
    up(r);
    return r;
}

// i 的下面变过了：重新算一遍，差 2 层就转。返回现在谁是头
int fix(int i) {
    up(i);
    int l = ls[i], r = rs[i];
    if (h[l] > h[r] + 1) {  // 左边太高
        // l 的右边更高：直接转，高的那一块还是一样低。先把它转到 l 的左边
        if (h[rs[l]] > h[ls[l]]) ls[i] = rotateLeft(l);
        return rotateRight(i);
    }
    if (h[r] > h[l] + 1) {  // 右边太高，反过来
        if (h[ls[r]] > h[rs[r]]) rs[i] = rotateRight(r);
        return rotateLeft(i);
    }
    return i;
}

// 在以 i 为头的树里加一个 x。转过以后头会变，所以要返回新的头
int insert(int i, int x) {
    if (!i) {
        key[++tot] = x;
        cnt[tot] = sz[tot] = h[tot] = 1;
        return tot;
    }
    if (x < key[i]) ls[i] = insert(ls[i], x);
    else if (x > key[i]) rs[i] = insert(rs[i], x);
    else cnt[i]++;
    return fix(i);
}

// 在以 i 为头的树里删一个 x，返回新的头
int erase(int i, int x) {
    if (!i) return 0;  // 没有 x，不用删
    if (x < key[i]) ls[i] = erase(ls[i], x);
    else if (x > key[i]) rs[i] = erase(rs[i], x);
    else if (cnt[i] > 1) cnt[i]--;
    else if (!ls[i] || !rs[i]) return ls[i] + rs[i];  // 最多一个孩子：孩子顶上来，没有孩子就是 0
    else {
        // 两个孩子都有：把右边最小的数搬过来，再去右边把它删掉
        int j = rs[i];
        while (ls[j]) j = ls[j];
        key[i] = key[j];
        cnt[i] = cnt[j];
        cnt[j] = 1;  // 整份都搬走了。改成 1，下面才会把 j 这个点整个删掉
        rs[i] = erase(rs[i], key[j]);
    }
    return fix(i);
}

// 比 x 小的有几个，再加 1
int getRank(int x) {
    int i = root, c = 0;
    while (i) {
        if (key[i] < x) {
            c += sz[ls[i]] + cnt[i];  // 左边的，还有自己，都比 x 小
            i = rs[i];
        } else {
            i = ls[i];  // 自己和右边的，都不比 x 小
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
        if (k <= sz[ls[i]]) i = ls[i];                    // 左边够 k 个，就在左边
        else if (k <= sz[ls[i]] + cnt[i]) return key[i];  // 加上自己就够了，就是自己
        else k -= sz[ls[i]] + cnt[i], i = rs[i];          // 在右边：前面这些先去掉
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
        if (op == 1) root = insert(root, x);
        else if (op == 2) root = erase(root, x);
        else if (op == 3) cout << getRank(x) << "\n";
        else if (op == 4) cout << getKth(x) << "\n";
        else if (op == 5) cout << getKth(getRank(x) - 1) << "\n";  // 比 x 小的里，最后一个
        else cout << getKth(getRank(x + 1)) << "\n";               // 不超过 x 的都数过去，下一个
    }
    return 0;
}
