// 做个实验：替罪羊树里的 ALPHA，取多少合适？
// 依次加入 1、2、……、n，看最后有几层，一共重建了多少个点
// 对应原库：class150/Code01_ShowDetails.java
// 测试链接：无
//
// 输入：一行两个数，ALPHA（0.5 到 1 之间）和 n（最大 10^4）
// 输出：两行。第一行是最后有几层，第二行是每次重建的点数加起来
// 样例输入：
// 0.7 10000
// 样例输出：
// 19
// 181368

#include <bits/stdc++.h>
using namespace std;

const int N = 10005;

double alpha;
int key[N], ls[N], rs[N];
int sz[N];
int root, tot;
int a[N], k;
int* bad;
long long cost;  // 一共重建了多少个点

void up(int i) {
    sz[i] = sz[ls[i]] + sz[rs[i]] + 1;
}

void insert(int& i, int x) {
    if (!i) {
        i = ++tot;
        key[i] = x;
        sz[i] = 1;
        return;
    }
    insert(x < key[i] ? ls[i] : rs[i], x);
    up(i);
    if (max(sz[ls[i]], sz[rs[i]]) > alpha * sz[i]) bad = &i;
}

void collect(int i) {
    if (!i) return;
    collect(ls[i]);
    a[++k] = i;
    collect(rs[i]);
}

int build(int l, int r) {
    if (l > r) return 0;
    int mid = (l + r) / 2, i = a[mid];
    ls[i] = build(l, mid - 1);
    rs[i] = build(mid + 1, r);
    up(i);
    return i;
}

int deep(int i) {
    return i ? max(deep(ls[i]), deep(rs[i])) + 1 : 0;
}

int main() {
    int n;
    cin >> alpha >> n;
    for (int x = 1; x <= n; x++) {
        bad = nullptr;
        insert(root, x);
        if (!bad) continue;
        k = 0;
        collect(*bad);
        *bad = build(1, k);
        cost += k;
    }
    cout << deep(root) << "\n" << cost << "\n";
    return 0;
}
