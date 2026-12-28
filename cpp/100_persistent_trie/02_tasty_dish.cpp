// 有 n 个数，m 次问 b、x、l、r：在第 l 个到第 r 个里选一个，加上 x，再异或 b，最大是多少？
// 对应原库：class159/Code04_Yummy1.java、class159/Code04_Yummy2.java
// 测试链接：https://www.luogu.com.cn/problem/P3293
//
// 输入：第一行 n、m（最大 2 × 10^5、10^5）；第二行 n 个数；后面 m 行，每行 b、x、l、r。数、b、x 都比 10^5 小
// 输出：每次问，打印一行
// 样例输入：
// 4 4
// 1 2 3 4
// 1 4 1 4
// 2 3 2 3
// 3 2 3 3
// 4 1 2 4
// 样例输出：
// 9
// 7
// 6
// 7

#include <bits/stdc++.h>
using namespace std;

// 数比 2^17 小，是 17 位。加上 x 以后比 2^18 小，是 18 位
const int N = 200005, B = 17, M = 1 << B, T = N * (B + 1);

int root[N];
int tr[T][2], cnt[T], tot;

int add(int i, int x) {
    int head = ++tot, j = head;
    cnt[j] = cnt[i] + 1;
    for (int b = B - 1; b >= 0; b--) {
        int c = x >> b & 1;
        tr[j][c ^ 1] = tr[i][c ^ 1];
        tr[j][c] = ++tot;
        i = tr[i][c], j = tr[j][c];
        cnt[j] = cnt[i] + 1;
    }
    return head;
}

// 第 v 棵比第 u 棵多出来的数里，有没有在 x 到 y 之间的。
// 前缀树的一个点，就是线段树的一格：头管着 0 到 M - 1，走 0 是小的一半，走 1 是大的一半
bool has(int u, int v, int l, int r, int x, int y) {
    if (r < x || y < l || cnt[u] == cnt[v]) return false;
    if (x <= l && r <= y) return true;
    int mid = (l + r) / 2;
    return has(tr[u][0], tr[v][0], l, mid, x, y) || has(tr[u][1], tr[v][1], mid + 1, r, x, y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        root[i] = add(root[i - 1], a);
    }
    while (m--) {
        int b, x, l, r;
        cin >> b >> x >> l >> r;
        int s = 0;  // 选中的数加上 x 是多少，从高位开始，一位一位地定
        for (int p = B; p >= 0; p--) {
            if (!(b >> p & 1)) s |= 1 << p;  // 想让这一位和 b 相反
            // 后面的 p 位随便，所以加上 x 以后，在 s 到 s + 2^p - 1 之间。再减掉 x，就是原来的数。没有，就换一边
            if (!has(root[l - 1], root[r], 0, M - 1, s - x, s + (1 << p) - 1 - x)) s ^= 1 << p;
        }
        cout << (s ^ b) << "\n";
    }
    return 0;
}
