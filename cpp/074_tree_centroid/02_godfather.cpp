// n 个人连成一棵树。拿掉一个人，剩下的会断成几块。谁拿掉以后，最大的一块最小，谁就可能是教父。把可能的人全部找出来
// 对应原库：class120/Code02_Godfather1.java、class120/Code02_Godfather2.java
// 测试链接：https://cses.fi/problemset/task/2079
//
// 输入：第一行 n（最大 200000）；下面 n - 1 行，每行两个人，中间有一条边
// 输出：网站只要一个，所以全部找出来以后，打印编号最小的
// 样例输入：
// 5
// 1 2
// 2 3
// 3 4
// 3 5
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
vector<int> g[N];
int par[N], sz[N], mx[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    vector<int> q = {1};
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        sz[u] = 1;
        for (int v : g[u])
            if (v != par[u]) {
                par[v] = u;
                q.push_back(v);
            }
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = q[i], p = par[u];
        mx[u] = max(mx[u], n - sz[u]);
        sz[p] += sz[u];
        mx[p] = max(mx[p], sz[u]);
    }
    vector<int> c;  // 重心，有 1 个或者 2 个
    // 每一块都不超过一半，就是重心。不用先找最小的是几。写成乘 2，不写成除以 2，就不用管 n 是单数还是双数
    for (int u = 1; u <= n; u++)
        if (mx[u] * 2 <= n) c.push_back(u);
    cout << c[0] << "\n";  // 全都要的话，就把 c 里的都打印出来
    return 0;
}
