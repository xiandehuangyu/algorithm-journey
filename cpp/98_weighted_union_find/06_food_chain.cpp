// 有 n 只动物，每只是 A、B、C 三种里的一种，A 吃 B，B 吃 C，C 吃 A。一个人说了 k 句话，有两种：
// 1 x y：x 和 y 是同一种        2 x y：x 吃 y
// 下面三种都是假话，假话要扔掉：和前面的真话矛盾；x 或者 y 比 n 大；说自己吃自己。一共有几句假话？
// 对应原库：class156/Code06_JudgeFoodChain.java
// 测试链接：https://www.luogu.com.cn/problem/P2024
//
// 输入：第一行 n（最大 5 万）、k（最大 10^5），后面 k 行，每行一句话
// 输出：假话有几句
// 样例输入：
// 100 7
// 1 101 1
// 2 1 2
// 2 2 3
// 2 3 3
// 1 1 3
// 2 3 1
// 1 5 5
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;

int fa[N];
int dist[N];  // i 和 fa[i] 是什么关系。0：同一种；1：i 吃 fa[i]；2：i 被 fa[i] 吃

int find(int i) {
    if (fa[i] == i) return i;
    int f = fa[i];
    fa[i] = find(f);
    dist[i] = (dist[i] + dist[f]) % 3;  // 吃两次，等于被吃；吃三次，又是同一种
    return fa[i];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; i++) fa[i] = i;
    int ans = 0;
    while (k--) {
        long long op, x, y;  // x、y 可能比 int 能存的还大
        cin >> op >> x >> y;
        if (x > n || y > n) {
            ans++;
            continue;
        }
        int v = op - 1;  // 从 x 到 y：同一种是 0，x 吃 y 是 1
        int xf = find(x), yf = find(y);
        if (xf == yf) {
            // 早就能算出来了。自己吃自己也在这里：算出来是 0，说的是 1
            if ((dist[x] - dist[y] + 3) % 3 != v) ans++;
        } else {
            fa[xf] = yf;
            dist[xf] = (-dist[x] + v + dist[y] + 3) % 3;  // 减完可能是负数，先加 3
        }
    }
    cout << ans << "\n";
    return 0;
}
