// n 个人连成一棵树。拿掉一个人，剩下的会断成几块。谁拿掉以后，最大的一块最小，谁就可能是教父。把可能的人全部找出来
// 对应原库：class120/Code02_Godfather.java
// 测试链接：http://poj.org/problem?id=3107
//
// 输入：第一行 n（最大 50000）；下面 n - 1 行，每行两个人，中间有一条边
// 输出：一行，编号从小到大
// 样例输入：
// 8
// 1 2
// 1 3
// 2 4
// 2 5
// 4 6
// 4 7
// 7 8
// 样例输出：
// 2 4

// 和 01_balancing_act.cpp 一样，POJ 的编译器很老，用老的写法
#include <algorithm>
#include <iostream>
using namespace std;

const int N = 50005;
int head[N], nxt[N * 2], to[N * 2], cnt;
int par[N], sz[N], mx[N], q[N];

void add(int u, int v) {
    to[++cnt] = v;
    nxt[cnt] = head[u];
    head[u] = cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        add(x, y);
        add(y, x);
    }
    int len = 0;
    q[len++] = 1;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        sz[u] = 1;
        for (int e = head[u]; e; e = nxt[e])
            if (to[e] != par[u]) {
                par[to[e]] = u;
                q[len++] = to[e];
            }
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = q[i], p = par[u];
        mx[u] = max(mx[u], n - sz[u]);
        sz[p] += sz[u];
        mx[p] = max(mx[p], sz[u]);
    }
    // 每一块都不超过一半，就是重心。不用先找最小的是几。写成乘 2，不写成除以 2，就不用管 n 是单数还是双数
    for (int u = 1; u <= n; u++)
        if (mx[u] * 2 <= n) cout << u << " ";
    cout << "\n";
    return 0;
}
