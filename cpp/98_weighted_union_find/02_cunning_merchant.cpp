// 有 n 个月，不知道每个月赚了多少。看到 m 条记录，每条是：第 s 个月到第 t 个月，一共赚了 v（可以是负数）
// 这些记录会不会互相矛盾？不矛盾打印 true，矛盾打印 false
// 对应原库：class156/Code02_CunningMerchant.java
// 测试链接：https://www.luogu.com.cn/problem/P2294
//
// 输入：第一行 w（小于 100），有 w 组
//       每组第一行 n（小于 100）、m（小于 1000），后面 m 行，每行 s、t、v
// 输出：每组打印一行
// 样例输入：
// 2
// 3 3
// 1 2 10
// 1 3 -5
// 3 3 -15
// 5 3
// 1 5 100
// 3 5 50
// 1 2 51
// 样例输出：
// true
// false

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 105;

int fa[N];
ll dist[N];  // 从 i 走到 fa[i]，要走多远

int find(int i) {
    if (fa[i] == i) return i;
    int f = fa[i];
    fa[i] = find(f);
    dist[i] += dist[f];
    return fa[i];
}

// 又来一句：从 l 走到 r，距离是 v。和以前说的矛盾，返回 false
bool say(int l, int r, ll v) {
    int lf = find(l), rf = find(r);
    if (lf == rf) return dist[l] - dist[r] == v;  // 早就能算出来了，看看一样不一样
    fa[lf] = rf;                                  // 两边以前没有关系，怎么说都不会矛盾，记下来
    dist[lf] = -dist[l] + v + dist[r];
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int w;
    cin >> w;
    while (w--) {
        int n, m;
        cin >> n >> m;
        for (int i = 1; i <= n + 1; i++) fa[i] = i, dist[i] = 0;  // 每一组都要重新开始
        bool ok = true;
        while (m--) {
            int s, t;
            ll v;
            cin >> s >> t >> v;
            if (!say(s, t + 1, v)) ok = false;  // 不能马上停，这一组剩下的还要读完
        }
        cout << (ok ? "true" : "false") << "\n";
    }
    return 0;
}
