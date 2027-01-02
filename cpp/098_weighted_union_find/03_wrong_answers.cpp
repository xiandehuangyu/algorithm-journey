// 有 n 个数，不知道是多少。一个人说了 m 句话，每句是：第 l 个数到第 r 个数，加起来是 v
// 一句话要是和前面没被扔掉的话矛盾，就是错的，马上扔掉，后面不再管它。一共有几句错的？
// 对应原库：class156/Code03_WrongAnswers.java
// 测试链接：https://acm.hdu.edu.cn/showproblem.php?pid=3038
// 测试链接：https://vjudge.net/problem/HDU-3038
//
// 输入：有很多组，读到没有为止。每组第一行 n（最大 20 万）、m（最大 4 万），后面 m 行，每行 l、r、v
// 输出：每组打印一行
// 样例输入：
// 10 5
// 1 10 100
// 7 10 28
// 1 3 32
// 4 6 41
// 6 6 1
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 200005;

int fa[N];
ll dist[N];  // 从 i 走到 fa[i]，要走多远
int st[N];   // 从 i 走到头，路上经过的点

// 路最长可能有几万个点，写成循环，不用递归，就不怕爆栈
int find(int i) {
    int top = 0;
    while (fa[i] != i) st[top++] = i, i = fa[i];
    while (top) {  // 从离头最近的开始改，一个一个往回
        int x = st[--top];
        dist[x] += dist[fa[x]];  // 它的父亲已经改好了，dist 就是父亲到头的距离
        fa[x] = i;
    }
    return i;
}

// 又来一句：从 l 走到 r，距离是 v。和以前说的矛盾，返回 false
bool say(int l, int r, ll v) {
    int lf = find(l), rf = find(r);
    if (lf == rf) return dist[l] - dist[r] == v;
    fa[lf] = rf;
    dist[lf] = -dist[l] + v + dist[r];
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    while (cin >> n >> m) {
        for (int i = 1; i <= n + 1; i++) fa[i] = i, dist[i] = 0;
        int ans = 0;
        while (m--) {
            int l, r;
            ll v;
            cin >> l >> r >> v;
            if (!say(l, r + 1, v)) ans++;  // 矛盾的时候，say 什么都没有改，等于扔掉了
        }
        cout << ans << "\n";
    }
    return 0;
}
