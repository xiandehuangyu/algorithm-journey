// n 盏灯，都是灭的，有些灯之间连着线。按一盏，它和跟它连着的，全都变一下。最少按几次，全都亮？
// 对应原库：class134/Code02_MinimumOperations.java
// 测试链接：https://www.luogu.com.cn/problem/P2962
//
// 输入：第一行 n m；接着 m 行，每行两盏灯，它们连着。n 最大 35
// 输出：最少按几次。保证一定能做到
// 样例输入：
// 5 6
// 1 2
// 1 3
// 4 2
// 3 4
// 2 5
// 5 3
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, m, ans;
ll a[40];   // a[i] 的第 j 位：按第 j 盏，第 i 盏会不会变。第 0 位是等号右边的，要变奇数次，都是 1
int w[40];  // w[c]：第 c 盏按不按，看第几行。0 是没有这一行，按不按都行

// 从第 n 盏往前，一盏一盏地定。已经按了 cnt 次。s 的第 j 位：第 j 盏按不按都行，决定按它
// s 的第 0 位一直是 1，这样 a[i] & s 里，就有等号右边的那个数
void dfs(int c, int cnt, ll s) {
    if (cnt >= ans) return;  // 已经不比找到的少了，不用往下试
    if (c == 0) {
        ans = cnt;
        return;
    }
    if (!w[c]) {
        dfs(c - 1, cnt, s);  // 先试不按。第一次试出来的，就不会太多
        dfs(c - 1, cnt + 1, s | 1LL << c);
    } else {
        // 第 w[c] 行里，别的灯都是按不按都行的，编号都比 c 大，已经定好了
        dfs(c - 1, cnt + __builtin_popcountll(a[w[c]] & s) % 2, s);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) a[i] = 1 | 1LL << i;
    while (m--) {
        int u, v;
        cin >> u >> v;
        a[u] |= 1LL << v;
        a[v] |= 1LL << u;
    }
    int r = 0;
    for (int c = 1; c <= n; c++) {
        int p = r + 1;
        while (p <= n && !(a[p] >> c & 1)) p++;
        if (p > n) continue;
        w[c] = ++r;
        swap(a[p], a[r]);
        for (int i = 1; i <= n; i++)
            if (i != r && (a[i] >> c & 1)) a[i] ^= a[r];
    }
    ans = n;  // 按两次等于没按，所以每盏最多按一次
    dfs(n, 0, 1);
    cout << ans << "\n";
    return 0;
}
