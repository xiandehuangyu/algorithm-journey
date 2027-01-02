// 并查集模板：n 个元素，一开始各自是一个集合。两种操作：查询两个元素在不在同一个集合、合并两个元素所在的集合
// 对应原库：class056/Code01_UnionFindNowCoder.java
// 测试链接：https://www.nowcoder.com/practice/e7ed657974934a30b2010046536a5372
//
// 输入：第一行 n m；接下来 m 行，每行 op x y。op 是 1 就查询 x 和 y，是 2 就合并（1 <= n, m <= 1e6）
// 输出：每个查询输出一行，Yes 或者 No
// 样例输入：
// 4 5
// 1 1 2
// 2 2 3
// 2 1 3
// 1 1 1
// 1 2 3
// 样例输出：
// No
// Yes
// Yes

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;
int fa[N];   // fa[x] 是 x 的上一级。代表元素的上一级是自己
int sz[N];   // 只有代表元素的 sz 有意义：这个集合有几个元素

// 找 x 所在集合的代表元素
int find(int x) {
    int root = x;
    while (root != fa[root]) root = fa[root];
    // 再走一遍同样的路，把经过的每个元素，都直接挂到代表元素下面，下次一步就能找到。这叫路径压缩
    while (x != root) {
        int up = fa[x];  // 先记下来，下一行就要改掉了
        fa[x] = root;
        x = up;
    }
    return root;
}

void unite(int x, int y) {  // 不能叫 union，它是 C++ 的关键字
    x = find(x), y = find(y);
    if (x == y) return;             // 已经在一起了。不判断的话，sz 会重复加
    if (sz[x] < sz[y]) swap(x, y);  // 小的挂到大的下面，这样变远了一步的元素比较少
    fa[y] = x;
    sz[x] += sz[y];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) fa[i] = i, sz[i] = 1;
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) cout << (find(x) == find(y) ? "Yes" : "No") << "\n";
        else unite(x, y);
    }
    return 0;
}
