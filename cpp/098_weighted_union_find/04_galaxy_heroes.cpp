// 有 30000 艘战舰，一开始每艘自己是一队。一共 T 个操作，有两种：
// M i j：i 在的那一整队，接到 j 在的那一队的队尾
// C i j：i 和 j 在同一队，就打印它们中间隔着几艘；不在同一队，打印 -1
// 对应原库：class156/Code04_LegendOfHeroes.java
// 测试链接：https://www.luogu.com.cn/problem/P1196
//
// 输入：第一行 T（最大 50 万），后面 T 行，每行一个操作，i 和 j 不一样
// 输出：每个 C 打印一行
// 样例输入：
// 4
// M 2 3
// C 1 2
// M 2 4
// C 4 2
// 样例输出：
// -1
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 30005;

int fa[N];    // 头就是这一队的排头
int dist[N];  // i 到 fa[i]，往前数几艘
int sz[N];    // 只有排头的有用：这一队有几艘

int find(int i) {
    if (fa[i] == i) return i;
    int f = fa[i];
    fa[i] = find(f);
    dist[i] += dist[f];
    return fa[i];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int i = 1; i < N; i++) fa[i] = i, sz[i] = 1;
    int t;
    cin >> t;
    while (t--) {
        char op;
        int i, j;
        cin >> op >> i >> j;
        int x = find(i), y = find(j);
        if (op == 'M') {
            if (x == y) continue;
            fa[x] = y;
            dist[x] = sz[y];  // x 接在 y 那一队的最后，前面正好有 sz[y] 艘
            sz[y] += sz[x];
        } else if (x != y) cout << "-1\n";
        else cout << abs(dist[i] - dist[j]) - 1 << "\n";  // 前面的艘数相减，再去掉自己
    }
    return 0;
}
