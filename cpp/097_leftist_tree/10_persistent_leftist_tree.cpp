// 有很多个版本的堆。0 号版本是空的。做 m 次操作，第 i 次操作造出 i 号版本，旧的版本都不能变
// 1 x v：x 号版本加一个数 v
// 2 x y：x 号版本和 y 号版本合起来（一样的数也都留着）
// 3 x：x 号版本去掉最小的数（本来就是空的，那还是空的）
// 每次操作以后，打印新版本里最小的数，空的打印 -1
// 对应原库：class155/Code03_PersistentLeftistTree1.java、class155/Code03_PersistentLeftistTree2.java
// 测试链接：没有。原库是和一个笨办法比着测的，这里改成了输入输出
//
// 输入：第一行 m（最大 10^5）。后面 m 行，每行一个操作（0 <= v <= 10^9，每个版本里最多 10^5 个数）
// 输出：m 行
// 样例输入：
// 7
// 1 0 5
// 1 1 3
// 1 0 4
// 2 2 3
// 3 4
// 3 5
// 2 2 5
// 样例输出：
// 5
// 3
// 4
// 3
// 4
// 5
// 3

#include <bits/stdc++.h>
using namespace std;

const int M = 100005;
// 每个版本最多 10^5 个数，一直往右走，最多经过 16 个点。所以合一次，最多抄 16 + 16 个点，加数的时候再多一个
const int T = M * 33;

int val[T], ls[T], rs[T], dist[T], tot;
int root[M];  // 每个版本的头

int newNode(int v) {
    val[++tot] = v;  // ls、rs、dist 本来就是 0
    return tot;
}

// 把 i 抄一份。孩子不抄，还是指着原来的，新的旧的一起用
int copyNode(int i) {
    val[++tot] = val[i], ls[tot] = ls[i], rs[tot] = rs[i], dist[tot] = dist[i];
    return tot;
}

int merge(int i, int j) {
    if (!i || !j) return i + j;
    if (val[i] > val[j]) swap(i, j);
    i = copyNode(i);  // 和以前只差这一行。下面要改 i，旧的版本还在用它，所以抄一份，改抄出来的
    rs[i] = merge(rs[i], j);
    if (dist[ls[i]] < dist[rs[i]]) swap(ls[i], rs[i]);
    dist[i] = dist[rs[i]] + 1;
    return i;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m;
    cin >> m;
    dist[0] = -1;
    val[0] = -1;  // 空的要打印 -1
    for (int i = 1; i <= m; i++) {
        int op, x, y;
        cin >> op >> x;
        x = root[x];
        if (op == 1) cin >> y, root[i] = merge(x, newNode(y));
        else if (op == 2) cin >> y, root[i] = merge(x, root[y]);
        else root[i] = merge(ls[x], rs[x]);  // x 是空的也没关系，0 号点的两个孩子都是 0
        cout << val[root[i]] << "\n";
    }
}
