// n 只猴子，每只有一个力气。一开始互相都不认识。后面有 m 次争吵，每次是 x 和 y：
// 已经认识的，打印 -1
// 不认识的，x 的朋友里力气最大的，和 y 的朋友里力气最大的，打一架，两只的力气都变成一半（向下取整）
// 打完以后，两边的猴子都互相认识了，打印这些猴子里最大的力气（自己也算自己的朋友）
// 对应原库：class154/Code03_MonkeyKing1.java、class154/Code03_MonkeyKing2.java
// 测试链接：https://www.luogu.com.cn/problem/P1456
//
// 输入：有很多组，一直读到没有为止。每组先是 n，再是 n 个力气（最大 32768），再是 m，再是 m 行 x y
//       （n、m 最大 10^5）
// 输出：每次争吵，打印一行
// 样例输入：
// 5
// 20
// 16
// 10
// 10
// 4
// 5
// 2 3
// 3 4
// 3 5
// 4 5
// 1 5
// 样例输出：
// 8
// 5
// 5
// -1
// 10

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int val[N], ls[N], rs[N], dist[N], fa[N];

int find(int i) {
    while (fa[i] != i) i = fa[i] = fa[fa[i]];
    return i;
}

int merge(int i, int j) {
    if (!i || !j) return i + j;
    if (val[i] < val[j]) swap(i, j);  // 这次要的是最大的，大的当头
    rs[i] = merge(rs[i], j);
    if (dist[ls[i]] < dist[rs[i]]) swap(ls[i], rs[i]);
    dist[i] = dist[rs[i]] + 1;
    fa[ls[i]] = fa[rs[i]] = i;
    return i;
}

// i 是头，打了一架，力气变成一半。返回这一堆新的头
// 不能直接改 val[i]：变小以后，它可能就不该当头了。所以先拿出来，改完再放回去
int fight(int i) {
    int r = merge(ls[i], rs[i]);
    fa[r] = r;
    val[i] /= 2;
    ls[i] = rs[i] = dist[i] = 0;  // i 现在是单独一个点，fa[i] 本来就是自己
    return merge(r, i);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    dist[0] = -1;
    int n, m, x, y;
    while (cin >> n) {
        for (int i = 1; i <= n; i++) {
            cin >> val[i];
            fa[i] = i;
            ls[i] = rs[i] = dist[i] = 0;  // 有很多组，上一组留下的要清掉
        }
        cin >> m;
        while (m--) {
            cin >> x >> y;
            x = find(x), y = find(y);
            if (x == y) cout << "-1\n";
            else cout << val[merge(fight(x), fight(y))] << "\n";
        }
    }
}
