// 有 n 个数，一开始每个数自己是一堆，这是第 0 版。一共 m 次操作，第 i 次操作以后，得到第 i 版。操作有三种：
// 1 a b：把 a 和 b 那两堆合成一堆
// 2 k：回到第 k 版的样子
// 3 a b：a 和 b 在不在一堆？
// 办法 2：可撤销。先把操作都读进来，把版本连成一棵树，走一遍（原库写的是办法 1）
// 对应原库：class165/Code01_PersistentUnionFind1.java
// 测试链接：https://www.luogu.com.cn/problem/P3402
//
// 输入：第一行 n（最大 10 万）、m（最大 20 万）；下面 m 行，每行一个操作
// 输出：每个操作 3，打印一行，在一堆是 1，不在是 0
// 样例输入：
// 5 6
// 1 1 2
// 3 1 2
// 2 0
// 3 1 2
// 2 1
// 3 1 2
// 样例输出：
// 1
// 0
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, M = 200005;

int n, m, op[M], x[M], y[M];
bool ans[M];
vector<int> g[M];  // g[i]：从第 i 版，一步变出来的是哪几版

int f[N], sz[N];
vector<int> st;  // 每到一个版本，正好放一个：谁挂到了别人下面，没有合并就放 0

int find(int a) {
    while (f[a] != a) a = f[a];
    return a;
}

void merge(int a, int b) {
    a = find(a), b = find(b);
    if (sz[a] < sz[b]) swap(a, b);
    if (a == b) b = 0;
    else f[b] = a, sz[a] += sz[b];
    st.push_back(b);
}

void undo() {
    int b = st.back(), a = f[b];
    st.pop_back();
    if (b) f[b] = b, sz[a] -= sz[b];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> op[i] >> x[i];
        if (op[i] != 2) cin >> y[i];
        g[op[i] == 2 ? x[i] : i - 1].push_back(i);  // 操作 2 是从第 x 版来的，别的都是从上一版来的
    }
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    vector<int> go = {0};
    while (!go.empty()) {
        int i = go.back();
        go.pop_back();
        if (i < 0) {
            undo();
            continue;
        }
        if (op[i] == 1) merge(x[i], y[i]);
        else st.push_back(0);  // 什么都没有改
        if (op[i] == 3) ans[i] = find(x[i]) == find(y[i]);
        go.push_back(-1);  // 从第 i 版变出来的，全都走完了，就退回去
        for (int j : g[i]) go.push_back(j);
    }
    for (int i = 1; i <= m; i++)
        if (op[i] == 3) cout << ans[i] << "\n";
    return 0;
}
