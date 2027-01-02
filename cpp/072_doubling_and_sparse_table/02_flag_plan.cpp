// 一圈边防站，顺时针编号 1 到 m。n 名战士，每名战士从 c 号站顺时针跑到 d 号站。没有谁跑的一段，包在别人的一段里面。
// 对每一名战士，问：如果一定要选这名战士，最少选几名，能把整圈都跑到？保证全部都去的话，一定能跑满一圈
// 对应原库：class117/Code01_FlagPlan.java
// 测试链接：https://www.luogu.com.cn/problem/P4155
//
// 输入：第一行 n（最大 200000）、m（不到 10^9）；下面 n 行，每行 c d
// 输出：一行 n 个数
// 样例输入：
// 4 8
// 2 5
// 4 7
// 6 1
// 7 3
// 样例输出：
// 3 3 4 3

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, H = 18;
struct Seg {
    long long l, r;  // 后面要接一圈，右头最大是 m 的 3 倍，约 30 亿，int 放不下
    int id;
} a[N * 2];
int n, m, ans[N];
int to[H][N * 2];  // to[p][i]：从第 i 段出发，往后接 2 的 p 次方名战士，最远接到第几段

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> a[i].l >> a[i].r;
        a[i].id = i;
        if (a[i].l > a[i].r) a[i].r += m;  // 跨过了起点，就让右头接着往后数
    }
    // 谁也不包着谁，所以左头从小到大排好，右头也是从小到大的
    sort(a + 1, a + n + 1, [](const Seg& p, const Seg& q) { return p.l < q.l; });
    // 把圈剪开，后面再接一圈一样的，就变成了一条直线
    for (int i = 1; i <= n; i++) a[i + n] = {a[i].l + m, a[i].r + m, a[i].id};
    // 能接上第 i 段的里面，最靠后的一段是 j。i 往后走，j 只会往后，不用回头
    for (int i = 1, j = 1; i <= n * 2; i++) {
        while (j < n * 2 && a[j + 1].l <= a[i].r) j++;
        to[0][i] = j;
    }
    for (int p = 1; p < H; p++)
        for (int i = 1; i <= n * 2; i++) to[p][i] = to[p - 1][to[p - 1][i]];
    for (int i = 1; i <= n; i++) {
        int x = i, cnt = 1;  // 自己算 1 名
        // 要到达 a[i].l + m，才是一整圈。接了还不够一圈，就接上
        for (int p = H - 1; p >= 0; p--)
            if (a[to[p][x]].r < a[i].l + m) {
                x = to[p][x];
                cnt += 1 << p;
            }
        ans[a[i].id] = cnt + 1;  // 再接一名，就满一圈了
    }
    for (int i = 1; i <= n; i++) cout << ans[i] << " ";
    cout << "\n";
    return 0;
}
