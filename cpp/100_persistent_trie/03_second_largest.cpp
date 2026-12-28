// 有 n 个数，两两不同。选连续的一段，最少两个：第二大的数，和这一段里别的随便一个数异或，最大是多少？
// 对应原库：class159/Code05_ALO1.java、class159/Code05_ALO2.java
// 测试链接：https://www.luogu.com.cn/problem/P4098
//
// 输入：第一行 n（最大 50000）；第二行 n 个数，每个数在 0 到 10^9 之间
// 输出：一个数
// 样例输入：
// 5
// 9 2 1 4 7
// 样例输出：
// 14

#include <bits/stdc++.h>
using namespace std;

const int N = 50005, B = 30, T = N * (B + 1);

int a[N], pre[N], nxt[N];  // pre、nxt：左边、右边的下一个数在哪里，已经拿走的不算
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

int best(int u, int v, int x) {
    int ans = 0;
    for (int b = B - 1; b >= 0; b--) {
        int c = (x >> b & 1) ^ 1;
        if (cnt[tr[v][c]] > cnt[tr[u][c]]) ans |= 1 << b;
        else c ^= 1;
        u = tr[u][c], v = tr[v][c];
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        root[i] = add(root[i - 1], a[i]);
        pre[i] = i - 1, nxt[i] = i + 1;
    }
    vector<int> id(n);
    iota(id.begin(), id.end(), 1);
    sort(id.begin(), id.end(), [](int x, int y) { return a[x] < a[y]; });
    int ans = 0;
    for (int i : id) {  // 从小到大。比 a[i] 小的都拿走了，剩下的都比它大
        int l = pre[i], r = nxt[i];
        // a[i] 是第二大，一段里就正好有一个比它大：要么是左边最近的 l，要么是右边最近的 r
        // 有 l、没有 r：从 pre[l] + 1 到 r - 1。有 r、没有 l：从 l + 1 到 nxt[r] - 1
        if (l > 0) ans = max(ans, best(root[pre[l]], root[r - 1], a[i]));
        if (r <= n) ans = max(ans, best(root[l], root[nxt[r] - 1], a[i]));
        nxt[l] = r, pre[r] = l;  // 把 i 拿走
    }
    cout << ans << "\n";
    return 0;
}
