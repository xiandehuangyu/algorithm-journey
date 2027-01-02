// 有 n 个犯人，关进两座监狱。有 m 对犯人有仇，每一对有一个仇恨值。关在同一座监狱，就会打起来
// 怎么分，才能让打起来的里面，最大的仇恨值最小？打印这个最小值，一个都不打，打印 0
// 对应原库：class156/Code07_DetainCriminals.java
// 测试链接：https://www.luogu.com.cn/problem/P1525
//
// 输入：第一行 n（最大 2 万）、m（最大 10^5），后面 m 行，每行 a、b、c：a 和 b 有仇，仇恨值是 c
// 输出：一个数
// 样例输入：
// 4 6
// 1 4 2534
// 2 3 3512
// 1 2 28351
// 1 3 6618
// 2 4 1805
// 3 4 12884
// 样例输出：
// 3512

#include <bits/stdc++.h>
using namespace std;

const int N = 20005;

int fa[N];     // 普通的并查集：在同一堆，就是一定关在同一座监狱
int enemy[N];  // i 的一个仇人，0 表示还没有

int find(int i) { return fa[i] == i ? i : fa[i] = find(fa[i]); }
void unite(int x, int y) { fa[find(x)] = find(y); }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) fa[i] = i;
    vector<array<int, 3>> e(m);  // {仇恨值, 犯人, 犯人}
    for (auto& [c, a, b] : e) cin >> a >> b >> c;
    sort(e.rbegin(), e.rend());  // 仇恨大的先分开
    int ans = 0;
    for (auto [c, a, b] : e) {
        if (find(a) == find(b)) {  // 已经只能关在一起了，分不开
            ans = c;
            break;
        }
        // 只有两座监狱：a 不能和 enemy[a] 一起，也不能和 b 一起，那么 enemy[a] 和 b 一定在另一座
        if (enemy[a]) unite(enemy[a], b);
        else enemy[a] = b;
        if (enemy[b]) unite(enemy[b], a);
        else enemy[b] = a;
    }
    cout << ans << "\n";
    return 0;
}
