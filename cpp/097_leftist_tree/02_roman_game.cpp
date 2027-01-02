// n 个士兵，每个人有一个分数（都不一样），一开始每个人自己是一个团。做 m 次操作，有两种：
// M i j：i 在的团和 j 在的团，合成一个团（有一个人已经死了，或者本来就是一个团，就不管）
// K i：把 i 在的团里分数最低的人杀掉，打印这个人的分数（i 已经死了，就打印 0）
// 和 01 是一样的题，只是输入的样子不同，n 大了 10 倍
// 对应原库：class154/Code01_LeftistTree3.java、class154/Code01_LeftistTree4.java
// 测试链接：https://www.luogu.com.cn/problem/P2713
//
// 输入：第一行 n（最大 10^6）。第二行 n 个分数。第三行 m（最大 10^5）。后面 m 行，每行一个操作
// 输出：每个 K，打印一行
// 样例输入：
// 5
// 100 90 66 99 10
// 7
// M 1 5
// K 1
// K 1
// M 2 3
// M 3 4
// K 5
// K 4
// 样例输出：
// 10
// 100
// 0
// 66

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;

int val[N], ls[N], rs[N], dist[N];
int fa[N];     // 并查集，走到头
bool gone[N];  // 已经死了

int find(int i) {
    while (fa[i] != i) i = fa[i] = fa[fa[i]];
    return i;
}

int merge(int i, int j) {
    if (!i || !j) return i + j;
    if (val[i] > val[j]) swap(i, j);  // 分数都不一样，不用管一样的时候谁当头
    rs[i] = merge(rs[i], j);
    if (dist[ls[i]] < dist[rs[i]]) swap(ls[i], rs[i]);
    dist[i] = dist[rs[i]] + 1;
    fa[ls[i]] = fa[rs[i]] = i;
    return i;
}

int pop(int i) {
    int r = merge(ls[i], rs[i]);
    fa[i] = fa[r] = r;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> val[i], fa[i] = i;
    dist[0] = -1;
    cin >> m;
    while (m--) {
        char op;
        int x, y;
        cin >> op >> x;
        if (op == 'M') {
            cin >> y;
            if (gone[x] || gone[y]) continue;
            x = find(x), y = find(y);
            if (x != y) merge(x, y);
        } else if (gone[x]) {
            cout << "0\n";
        } else {
            x = find(x);
            cout << val[x] << "\n";
            gone[x] = true;
            pop(x);
        }
    }
}
