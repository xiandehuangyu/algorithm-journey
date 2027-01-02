// 题目和 02 一样：一开始有 n 个数，再做 m 次操作，每次的 x 要先异或上一次的答案
// 这个文件用 Treap 来做。树的部分和 13 一模一样，只是数组开大了，main 换了
// 对应原库：class151/FollowUp1.java、class151/FollowUp2.java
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
    int n, m;
    cin >> n >> m;
    while (n--) {
        int x;
        cin >> x;
        insert(root, x);
    }
    int last = 0, ans = 0;
    while (m--) {
        int op, x;
        cin >> op >> x;
        x ^= last;
        if (op == 1) {
            insert(root, x);
        } else if (op == 2) {
            erase(root, x);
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
