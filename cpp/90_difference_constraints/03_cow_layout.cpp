// n 头奶牛按编号从左往右排，可以站在同一个地方。有的两头，距离不能超过 d；有的两头，距离不能小于 d。1 号和 n 号最远能隔多远
// 对应原库：class142/Code03_LayoutCow.java
// 测试链接：https://www.luogu.com.cn/problem/P4878
//
// 输入：第一行 n p q（n 最大 1000，p、q 最大 10000）；接着 p 行，每行 A B D：距离不超过 D；再 q 行，每行 A B D：距离不小于 D
//       （A < B，D 最大 10^6）
// 输出：最远的距离。怎么站都不行，打印 -1；可以隔无限远，打印 -2
// 样例输入：
// 4 2 1
// 1 3 10
// 2 4 20
// 2 3 3
// 样例输出：
// 27

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 1005, M = 21005;  // p + q + n - 1 条边
const ll INF = 1e18;
int n, p, q, cnt, a[M], b[M], c[M];
ll x[N];

// B 最多比 A 大 C
void add(int A, int B, int C) {
    cnt++;
    a[cnt] = A;
    b[cnt] = B;
    c[cnt] = C;
}

// 哪个条件不对，就变小到刚刚好。有矛盾，返回 false
bool run() {
    for (int t = 1; t <= n; t++) {
        bool change = false;
        for (int i = 1; i <= cnt; i++)
            if (x[b[i]] > x[a[i]] + c[i]) {
                x[b[i]] = x[a[i]] + c[i];
                change = true;
            }
        if (!change) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> p >> q;
    for (int i = 1; i <= p + q; i++) {
        int A, B, D;
        cin >> A >> B >> D;
        if (i <= p) add(A, B, D);  // B 在右边，最多大 D
        else add(B, A, -D);        // B 至少大 D，反过来说，A 最多比 B 大 -D
    }
    for (int i = 1; i < n; i++) add(i + 1, i, 0);  // 按编号排好：i 最多比 i + 1 大 0
    // 1 号站在 0，别的先放到很远很远，再一个一个拉回来，每头都停在最远能站的地方。
    // 很远也是一个普通的数，照样会变小，所以 1 号管不到的地方有矛盾，也能发现
    fill(x + 1, x + n + 1, INF);
    x[1] = 0;
    if (!run()) cout << "-1\n";
    else if (x[n] > INF / 2) cout << "-2\n";  // 没有东西拉住它，还在很远很远的地方
    else cout << x[n] << "\n";
    return 0;
}
