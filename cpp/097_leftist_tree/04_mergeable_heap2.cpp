// n 个数 a[1..n]，n 个集合，一开始第 i 个集合里只有第 i 个数。做 m 次操作，有四种：
// 0 x y：从集合 x 里删掉第 y 个数（保证它在里面）
// 1 x：打印集合 x 里最小的数（保证不是空的）
// 2 x y：集合 y 里的数全部放进集合 x，以后不会再用到集合 y
// 3 x y z：第 y 个数改成 z（保证它在集合 x 里，而且 z 比原来小）
// 对应原库：class154/FollowUp1.java、class154/FollowUp2.java
// 测试链接：https://www.luogu.com.cn/problem/P11266
//
// 输入：第一行 n、m（最大 10^6）。第二行 n 个数。后面 m 行，每行一个操作
// 输出：每个操作 1，打印一行
// 样例输入：
// 5 5
// 1 2 3 4 4
// 2 4 5
// 3 4 5 3
// 1 4
// 0 4 5
// 1 4
// 样例输出：
// 3
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;

long long val[N];  // 一直减，最多会到 -10^15，要用 long long
int ls[N], rs[N], dist[N];
int up[N];    // 树上真正的父亲，头的父亲是 0。要删中间的点，就得知道是谁连着它
int root[N];  // 每个集合的头。题目直接告诉你是哪个集合，所以不用并查集

int merge(int i, int j) {
    if (!i || !j) return i + j;
    if (val[i] > val[j]) swap(i, j);
    rs[i] = merge(rs[i], j);
    up[rs[i]] = i;  // 左孩子没有换过，不用管
    if (dist[ls[i]] < dist[rs[i]]) swap(ls[i], rs[i]);
    dist[i] = dist[rs[i]] + 1;
    return i;
}

// 从头是 h 的那一堆里删掉 i，i 在哪里都行。返回新的头，删空了返回 0
int erase(int h, int i) {
    int f = up[i], s = merge(ls[i], rs[i]);  // 左右两堆合起来，顶替 i 的位置
    up[s] = f;
    ls[i] = rs[i] = dist[i] = up[i] = 0;  // i 变回单独一个点，后面可能还要放回来
    if (!f) return s;                     // 删的就是头
    (ls[f] == i ? ls[f] : rs[f]) = s;
    // f 的一个孩子换了，f 的 dist 可能要改。f 改了，再上面一层可能也要改
    for (; f; f = up[f]) {
        if (dist[ls[f]] < dist[rs[f]]) swap(ls[f], rs[f]);
        if (dist[f] == dist[rs[f]] + 1) break;  // 没有变，上面的也都不用改了
        dist[f] = dist[rs[f]] + 1;
    }
    return h;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> val[i], root[i] = i;
    dist[0] = -1;
    while (m--) {
        int op, x, y;
        cin >> op >> x;
        if (op == 1) {
            cout << val[root[x]] << "\n";
            continue;
        }
        cin >> y;
        if (op == 2) {
            root[x] = merge(root[x], root[y]);
            continue;
        }
        root[x] = erase(root[x], y);
        if (op == 3) {  // 改一个数：删掉，改好，再放回去
            cin >> val[y];
            root[x] = merge(root[x], y);
        }
    }
}
