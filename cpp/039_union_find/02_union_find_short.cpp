// 并查集模板，最短的写法：递归的路径压缩，不做"小的挂到大的下面"
// 对应原库：class056/Code02_UnionFindLuogu.java
// 测试链接：https://www.luogu.com.cn/problem/P3367
//
// 输入：第一行 n m；接下来 m 行，每行 z x y。z 是 1 就合并 x 和 y，是 2 就查询（1 <= n <= 2e5，1 <= m <= 1e6）
// 输出：每个查询输出一行，在同一个集合是 Y，不在是 N
// 样例输入：
// 4 7
// 2 1 2
// 1 1 2
// 2 1 2
// 1 3 4
// 2 1 4
// 1 2 3
// 2 1 4
// 样例输出：
// N
// Y
// N
// Y

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
int fa[N];

// 赋值语句本身的值，就是赋的那个值，所以能写成一行：找到代表元素，记到 fa[x] 里，再返回。
// 第一次查询时，递归可能很深（最多 n 层），n 达到 1e6 时有爆栈的危险，要用 01_union_find.cpp 里循环的写法
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) fa[i] = i;
    while (m--) {
        int z, x, y;
        cin >> z >> x >> y;
        // 只有路径压缩，已经够快了。两个本来就在一起时，相当于 fa[代表] = 代表，没有影响
        if (z == 1) fa[find(x)] = find(y);
        else cout << (find(x) == find(y) ? "Y" : "N") << "\n";
    }
    return 0;
}
