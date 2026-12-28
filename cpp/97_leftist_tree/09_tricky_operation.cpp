// n 个点，每个点有一个权值，一开始互相都不连。做 Q 次操作，有七种：
// U x y：x 和 y 之间连一条边
// A1 x v：x 的权值加 v
// A2 x v：和 x 连通的所有点（包括 x），权值都加 v
// A3 v：所有的点，权值都加 v
// F1 x：打印 x 的权值
// F2 x：打印和 x 连通的所有点里，最大的权值
// F3：打印所有点里，最大的权值
// 对应原库：class155/Code02_TrickyOperation1.java、class155/Code02_TrickyOperation2.java
// 测试链接：https://www.luogu.com.cn/problem/P3273
//
// 输入：第一行 n（最大 3×10^5）。第二行 n 个权值。第三行 Q（最大 3×10^5）。后面 Q 行，每行一个操作
//       （权值和 v 的绝对值，最大 1000）
// 输出：每个 F1、F2、F3，打印一行
// 样例输入：
// 3
// 0 0 0
// 8
// A1 3 -20
// A1 2 20
// U 1 3
// A2 1 10
// F1 3
// F2 3
// A3 -10
// F3
// 样例输出：
// -10
// 10
// 10

#include <bits/stdc++.h>
using namespace std;

const int N = 300005;

// i 真正的权值 = val[i] + add[这一堆的头] + all
int val[N];
int add[N];  // 只有头的 add 有用：这一堆每个点都要加的数
int all;     // 所有的点都要加的数
int sz[N];   // 只有头的 sz 有用：这一堆有几个点
int ls[N], rs[N], dist[N];
int up[N];           // 树上真正的父亲
int fa[N];           // 并查集，走到头
multiset<int> tops;  // 每一堆最大的权值（没有算 all），F3 看这里最大的

int find(int i) {
    while (fa[i] != i) i = fa[i] = fa[fa[i]];
    return i;
}

int merge(int i, int j) {
    if (!i || !j) return i + j;
    if (val[i] < val[j]) swap(i, j);
    rs[i] = merge(rs[i], j);
    up[rs[i]] = i;
    if (dist[ls[i]] < dist[rs[i]]) swap(ls[i], rs[i]);
    dist[i] = dist[rs[i]] + 1;
    fa[ls[i]] = fa[rs[i]] = i;
    return i;
}

// 头是 h 的这一堆，不管是合并还是改数，最大的权值可能会变，所以改之前先拿走，改完再放回去
void take(int h) { tops.erase(tops.find(val[h] + add[h])); }
void put(int h) { tops.insert(val[h] + add[h]); }

// 头是 i 的这一堆，每个点的 val 真的都加上 v，一个一个地加
void addEach(int i, int v) {
    static int st[N];  // 不用递归：往左走的路可能很长，会爆栈
    int top = 0;
    st[++top] = i;
    while (top) {
        i = st[top--];
        val[i] += v;
        if (ls[i]) st[++top] = ls[i];
        if (rs[i]) st[++top] = rs[i];
    }
}

// 头是 x 的一堆，和头是 y 的一堆，合起来
void unite(int x, int y) {
    take(x), take(y);
    if (sz[x] > sz[y]) swap(x, y);  // 让 x 是人少的那一堆
    addEach(x, add[x] - add[y]);    // 只改人少的这一堆：改完以后，两堆都是加 add[y]，才能放在一起比大小
    int a = add[y], s = sz[x] + sz[y];
    int h = merge(x, y);
    add[h] = a, sz[h] = s;
    put(h);
}

// x 自己加上 v。先从堆里拿出来，改完再放回同一堆
void change(int x, int v) {
    int h = find(x), a = add[h], s = sz[h];
    take(h);
    int f = up[x], t = merge(ls[x], rs[x]);
    up[t] = f;
    if (f) (ls[f] == x ? ls[f] : rs[f]) = t;
    else h = t;
    for (; f; f = up[f]) {
        if (dist[ls[f]] < dist[rs[f]]) swap(ls[f], rs[f]);
        if (dist[f] == dist[rs[f]] + 1) break;
        dist[f] = dist[rs[f]] + 1;
    }
    fa[t] = h;
    ls[x] = rs[x] = dist[x] = up[x] = 0;
    fa[x] = x;
    val[x] += v;
    h = merge(h, x);
    add[h] = a, sz[h] = s;  // 头可能换了，记在头上的东西要跟着搬过去
    put(h);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n;
    dist[0] = -1;
    for (int i = 1; i <= n; i++) {
        cin >> val[i];
        fa[i] = i, sz[i] = 1;
        put(i);
    }
    cin >> q;
    while (q--) {
        string op;
        int x, y;
        cin >> op;
        if (op == "F3") {
            cout << *tops.rbegin() + all << "\n";
            continue;
        }
        cin >> x;
        if (op == "A3") {
            all += x;
        } else if (op == "F1") {
            cout << val[x] + add[find(x)] + all << "\n";
        } else if (op == "F2") {
            int h = find(x);
            cout << val[h] + add[h] + all << "\n";
        } else {
            cin >> y;
            if (op == "U") {
                x = find(x), y = find(y);
                if (x != y) unite(x, y);
            } else if (op == "A1") {
                change(x, y);
            } else {
                int h = find(x);
                take(h);
                add[h] += y;
                put(h);
            }
        }
    }
}
