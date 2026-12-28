// 有 n 个数，m 个操作。A x：最后面多一个数 x。Q l r x：在第 l 个到第 r 个里选一个位置 p，
// 把第 p 个一直到最后一个都异或起来，再异或 x，最大是多少？
// 对应原库：class159/Code01_MaxXor1.java、class159/Code01_MaxXor2.java
// 测试链接：https://www.luogu.com.cn/problem/P4735
//
// 输入：第一行 n、m（最大都是 3 × 10^5）；第二行 n 个数，每个数在 0 到 10^7 之间；后面 m 行，每行一个操作
// 输出：每个 Q，打印一行
// 样例输入：
// 5 5
// 2 6 4 3 6
// A 1
// Q 3 5 4
// A 4
// Q 5 7 0
// Q 3 6 6
// 样例输出：
// 4
// 5
// 6

#include <bits/stdc++.h>
using namespace std;

// 10^7 比 2^24 小，所以一个数是 24 位。每放一个数，新建一个头和 24 个点
const int N = 600005, B = 24, T = N * (B + 1);

int root[N];
int tr[T][2], cnt[T], tot;  // tr[i][c]：从 i 走，这一位是 c 的在哪。cnt[i]：有几个数走过这里

// 旧的头是 i。多放一个数 x，返回新的头。旧的点一个字都不改
int add(int i, int x) {
    int head = ++tot, j = head;
    cnt[j] = cnt[i] + 1;
    for (int b = B - 1; b >= 0; b--) {
        int c = x >> b & 1;
        tr[j][c ^ 1] = tr[i][c ^ 1];  // x 不走的那一边没有变，接着用旧的
        tr[j][c] = ++tot;             // x 走的这一边，新建一个
        i = tr[i][c], j = tr[j][c];   // 旧的和新的，一起往下走
        cnt[j] = cnt[i] + 1;
    }
    return head;
}

// 第 v 棵比第 u 棵多出来的数里，选一个和 x 异或，最大是多少
int best(int u, int v, int x) {
    int ans = 0;
    for (int b = B - 1; b >= 0; b--) {
        int c = (x >> b & 1) ^ 1;                          // 想走和 x 相反的一边
        if (cnt[tr[v][c]] > cnt[tr[u][c]]) ans |= 1 << b;  // 那边有数，这一位就是 1
        else c ^= 1;                                       // 没有，只能走和 x 一样的一边
        u = tr[u][c], v = tr[v][c];
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    // s 是前 i 个数的异或。第 p 个到最后一个的异或，就是 s[n] ^ s[p - 1]，所以选的是 s[l - 1] 到 s[r - 1]
    // root[i] 里放前 i 个：s[0]、s[1]、……、s[i - 1]。这样 l = 1 的时候也不用另外判断
    int s = 0;
    root[1] = add(root[0], s);
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        s ^= x;
        root[i + 1] = add(root[i], s);
    }
    while (m--) {
        char op;
        int l, r, x;
        cin >> op;
        if (op == 'A') {
            cin >> x;
            s ^= x;
            n++;
            root[n + 1] = add(root[n], s);
        } else {
            cin >> l >> r >> x;
            cout << best(root[l - 1], root[r], s ^ x) << "\n";  // 从 s[l - 1] 到 s[r - 1]
        }
    }
    return 0;
}
