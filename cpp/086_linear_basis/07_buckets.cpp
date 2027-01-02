// 一排桶。两种操作：1 k x 是往第 k 个桶里放一个球，球上写着 x；2 l r 是问，
// 从第 l 个到第 r 个桶里，随便拿几个球出来，异或起来最大是多少（拿完放回去）
// 对应原库：class137/Code02_BucketMaximumXor.java
// 测试链接：https://www.luogu.com.cn/problem/P4839
//
// 输入：第一行 n 和 m，n 次操作，m 个桶，最大都是 50000；接着 n 行，每行一次操作。x 比 2 的 31 次方小
// 输出：每次问，输出一行
// 样例输入：
// 5 3
// 1 1 2
// 1 2 3
// 1 3 4
// 2 1 2
// 2 1 3
// 样例输出：
// 3
// 7

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;
int n, m;

struct Basis {
    int b[31];  // b[i]：留下来的数里，最高的 1 在第 i 位的那一个。0 是还没有

    void add(int x) {
        for (int i = 30; i >= 0; i--) {
            if (!(x >> i & 1)) continue;
            if (!b[i]) {
                b[i] = x;
                return;
            }
            x ^= b[i];
        }
    }
};

Basis t[N << 2];  // t[i]：线段树的第 i 格管的那几个桶，球全放在一起，留下来的数
Basis s;          // 这一次问，一共留下来的数

// 往第 x 个桶里放一个 v。路过的每一格都管着它，所以都要放
void change(int i, int l, int r, int x, int v) {
    t[i].add(v);
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (x <= mid) change(i << 1, l, mid, x, v);
    else change(i << 1 | 1, mid + 1, r, x, v);
}

// 把第 x 个到第 y 个桶留下来的数，全都放进 s
void query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) {
        for (int v : t[i].b)
            if (v) s.add(v);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) query(i << 1, l, mid, x, y);
    if (y > mid) query(i << 1 | 1, mid + 1, r, x, y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    while (n--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) {
            change(1, 1, m, x, y);
        } else {
            s = {};  // 每次问，都从空的开始
            query(1, 1, m, x, y);
            int ans = 0;
            for (int i = 30; i >= 0; i--) ans = max(ans, ans ^ s.b[i]);
            cout << ans << "\n";
        }
    }
    return 0;
}
