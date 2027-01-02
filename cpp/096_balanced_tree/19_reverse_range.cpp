// 1～n 从小到大排成一排，做 m 次操作：每次给 l r，把第 l 个到第 r 个倒过来。最后打印这一排数
// 对应原库：class152/Code04_LiteraryTree1.java、class152/Code04_LiteraryTree2.java
// 测试链接：https://www.luogu.com.cn/problem/P3391
//
// 输入：第一行 n m（最大 10^5）。后面 m 行，每行 l r
// 输出：一行 n 个数
// 样例输入：
// 5 3
// 1 3
// 1 3
// 1 4
// 样例输出：
// 4 3 2 1 5

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int key[N], ls[N], rs[N], sz[N];
unsigned pri[N];
bool rev[N];  // 懒标记：以 i 为头的这棵树，还欠着翻一次
int root, tot;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void up(int i) { sz[i] = sz[ls[i]] + sz[rs[i]] + 1; }

// 欠着的，现在还：自己的左右孩子换过来，再让两个孩子各欠一次
void down(int i) {
    if (!rev[i]) return;
    swap(ls[i], rs[i]);
    rev[ls[i]] = !rev[ls[i]];
    rev[rs[i]] = !rev[rs[i]];
    rev[i] = false;
}

// 前 k 个归 l，剩下的归 r
void split(int i, int k, int& l, int& r) {
    if (!i) {
        l = r = 0;
        return;
    }
    down(i);  // 要看左右孩子了，先还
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
        down(l);  // 要改右孩子了，先还
        rs[l] = merge(rs[l], r);
        up(l);
        return l;
    }
    down(r);
    ls[r] = merge(l, ls[r]);
    up(r);
    return r;
}

void print(int i) {
    if (!i) return;
    down(i);
    print(ls[i]);
    cout << key[i] << " ";
    print(rs[i]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        key[++tot] = i;
        sz[tot] = 1;
        pri[tot] = rng();
        root = merge(root, tot);
    }
    while (m--) {
        int x, y, l, mid, r;
        cin >> x >> y;
        split(root, y, l, r);
        split(l, x - 1, l, mid);  // mid：第 x 个到第 y 个
        rev[mid] = !rev[mid];
        root = merge(merge(l, mid), r);
    }
    print(root);
    cout << "\n";
    return 0;
}
