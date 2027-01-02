// 6 种操作和上一题一样，不同的地方：
// 一开始就有 n 个数；操作最多有 100 万次；每次给的 x 要先异或上一次的答案，才是真的 x（一开始是 0）
// 对应原库：class148/FollowUp1.java、class148/FollowUp2.java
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

const int N = 1100005;  // 一开始的 10 万个，再加上后面的 100 万个

int key[N], cnt[N];
int ls[N], rs[N];
int sz[N], h[N];
int root, tot;

void up(int i) {
    sz[i] = sz[ls[i]] + sz[rs[i]] + cnt[i];
    h[i] = max(h[ls[i]], h[rs[i]]) + 1;
}

int rotateRight(int i) {
    int l = ls[i];
    ls[i] = rs[l];
    rs[l] = i;
    up(i);
    up(l);
    return l;
}

int rotateLeft(int i) {
    int r = rs[i];
    rs[i] = ls[r];
    ls[r] = i;
    up(i);
    up(r);
    return r;
}

int fix(int i) {
    up(i);
    int l = ls[i], r = rs[i];
    if (h[l] > h[r] + 1) {
        if (h[rs[l]] > h[ls[l]]) ls[i] = rotateLeft(l);
        return rotateRight(i);
    }
    if (h[r] > h[l] + 1) {
        if (h[ls[r]] > h[rs[r]]) rs[i] = rotateRight(r);
        return rotateLeft(i);
    }
    return i;
}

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

int erase(int i, int x) {
    if (!i) return 0;
    if (x < key[i]) ls[i] = erase(ls[i], x);
    else if (x > key[i]) rs[i] = erase(rs[i], x);
    else if (cnt[i] > 1) cnt[i]--;
    else if (!ls[i] || !rs[i]) return ls[i] + rs[i];
    else {
        int j = rs[i];
        while (ls[j]) j = ls[j];
        key[i] = key[j];
        cnt[i] = cnt[j];
        cnt[j] = 1;
        rs[i] = erase(rs[i], key[j]);
    }
    return fix(i);
}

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
        root = insert(root, x);
    }
    int last = 0, ans = 0;  // last：上一次的答案；ans：到现在为止，全部异或起来
    while (m--) {
        int op, x;
        cin >> op >> x;
        x ^= last;  // 上一次的答案没算出来，就不知道这一次问的是谁。所以只能来一个，做一个
        if (op == 1) {
            root = insert(root, x);
        } else if (op == 2) {
            root = erase(root, x);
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
