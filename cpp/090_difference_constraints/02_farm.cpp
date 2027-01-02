// n 个农场，m 条记忆：a 比 b 至少多 c，a 比 b 最多多 c，a 和 b 一样多。这些记忆能不能都是对的
// 对应原库：class142/Code02_KsFarm.java
// 测试链接：https://www.luogu.com.cn/problem/P1993
//
// 输入：第一行 n m（最大 5000）；接着 m 行，1 a b c：a 比 b 至少多 c；2 a b c：a 比 b 最多多 c；3 a b：一样多（c 最大 5000）
// 输出：能，打印 Yes；不能，打印 No
// 样例输入：
// 3 3
// 3 1 2
// 1 1 3 1
// 2 2 3 2
// 样例输出：
// Yes

#include <bits/stdc++.h>
using namespace std;

const int M = 10005;  // 一样多，要变成两条边，所以是 m 的 2 倍
int n, m, cnt, a[M], b[M], c[M];
long long x[M];

// B 最多比 A 大 C：从 A 到 B，一条长 C 的边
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
    cin >> n >> m;
    while (m--) {
        int op, A, B, C = 0;
        cin >> op >> A >> B;
        if (op != 3) cin >> C;
        // 全都换成"谁最多比谁大多少"
        if (op == 1) {
            add(A, B, -C);  // A 至少多 C，反过来说，B 最多比 A 大 -C
        } else if (op == 2) {
            add(B, A, C);
        } else {
            add(A, B, 0);  // 一样多，就是谁也不比谁大
            add(B, A, 0);
        }
    }
    cout << (run() ? "Yes" : "No") << "\n";
    return 0;
}
