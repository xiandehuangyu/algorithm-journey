// 有 n 个人，告诉你 m 条关系，有两种：
// F p q：p 和 q 是朋友        E p q：p 和 q 是敌人
// 朋友的朋友是朋友，敌人的敌人也是朋友。是朋友，就一定在同一个团伙。最多有几个团伙？
// （不会有两个人又是朋友，又是敌人）
// 对应原库：class156/Code08_Gangster.java
// 测试链接：https://www.luogu.com.cn/problem/P1892
//
// 输入：第一行 n（最大 1000），第二行 m（最大 5000），后面 m 行，每行一条关系
// 输出：一个数
// 样例输入：
// 6
// 4
// E 1 4
// F 3 5
// F 4 6
// E 1 2
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 1005;

int fa[N];     // 普通的并查集：在同一堆，就是同一个团伙
int enemy[N];  // i 的一个敌人，0 表示还没有

int find(int i) { return fa[i] == i ? i : fa[i] = find(fa[i]); }
void unite(int x, int y) { fa[find(x)] = find(y); }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) fa[i] = i;
    while (m--) {
        char op;
        int p, q;
        cin >> op >> p >> q;
        if (op == 'F') {
            unite(p, q);
            continue;
        }
        // p 的敌人，互相都是朋友：q 和 p 以前的敌人合起来。以前没有敌人，就先记着
        if (enemy[p]) unite(enemy[p], q);
        else enemy[p] = q;
        if (enemy[q]) unite(enemy[q], p);
        else enemy[q] = p;
    }
    int ans = 0;
    for (int i = 1; i <= n; i++) ans += fa[i] == i;  // 有几个头，就有几个团伙
    cout << ans << "\n";
    return 0;
}
