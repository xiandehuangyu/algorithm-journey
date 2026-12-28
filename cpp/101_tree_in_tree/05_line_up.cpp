// n 个小朋友排成一排，每个人有身高。前面的比后面的高，就是一个逆序对
// m 次，每次交换两个位置上的小朋友。一开始和每次交换以后，都要回答：一共有几个逆序对？
// 对应原库：class160/Code06_LineUp1.java、class160/Code06_LineUp2.java
// 测试链接：https://www.luogu.com.cn/problem/P1975
// 数据更大的：https://www.luogu.com.cn/problem/P12685
//
// 输入：第一行 n；第二行 n 个身高，在 1 到 10^9 之间；第三行 m；后面 m 行，每行两个不一样的位置
//       P1975 的 n 最大 2 × 10^4，m 最大 2000；P12685 的 n、m 最大都是 2 × 10^5。这个程序两道题都能用
// 输出：一共 m + 1 行，第一行是一开始的，后面每次交换打印一行
// 样例输入：
// 3
// 130 150 140
// 2
// 2 3
// 1 3
// 样例输出：
// 1
// 0
// 3

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 200005, T = 70000000;

int n, m, s;
int a[N];
int root[N];  // 外面是树状数组，管位置；里面是线段树，管身高。和 02 一样
int ls[T], rs[T], cnt[T], tot;

void innerAdd(int& i, int l, int r, int x, int v) {
    if (!i) i = ++tot;
    cnt[i] += v;
    if (l == r) return;
    int mid = (l + r) / 2;
    if (x <= mid) innerAdd(ls[i], l, mid, x, v);
    else innerAdd(rs[i], mid + 1, r, x, v);
}

void change(int p, int x, int v) {
    for (; p <= n; p += p & -p) innerAdd(root[p], 1, s, x, v);
}

int at[40], sg[40];  // 要用到的几棵树：现在走到了哪个点，是加还是减

// 第 x 个到第 y 个人里，前 k 矮的身高，一共有几个人。就是 03 的 pick 和 upTo，写在一起
int ask(int x, int y, int k) {
    if (k == 0) return 0;
    int num = 0;
    for (int p = y; p; p -= p & -p) at[num] = root[p], sg[num++] = 1;
    for (int p = x - 1; p; p -= p & -p) at[num] = root[p], sg[num++] = -1;
    int l = 1, r = s, ans = 0;
    while (l < r) {
        int mid = (l + r) / 2;
        if (k <= mid) {
            for (int i = 0; i < num; i++) at[i] = ls[at[i]];
            r = mid;
        } else {
            for (int i = 0; i < num; i++) ans += sg[i] * cnt[ls[at[i]]], at[i] = rs[at[i]];
            l = mid + 1;
        }
    }
    for (int i = 0; i < num; i++) ans += sg[i] * cnt[at[i]];
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<int> b(a + 1, a + n + 1);
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    s = b.size();
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        a[i] = lower_bound(b.begin(), b.end(), a[i]) - b.begin() + 1;
        ans += i - 1 - ask(1, i - 1, a[i]);  // 这时候只放了前面的 i - 1 个人，去掉不比 i 高的，剩下的都比 i 高
        change(i, a[i], 1);
    }
    cout << ans << "\n";
    cin >> m;
    while (m--) {
        int l, r;
        cin >> l >> r;
        if (l > r) swap(l, r);
        int x = min(a[l], a[r]), y = max(a[l], a[r]);
        if (x != y) {
            // 先看矮的在前、高的在后，换一下会多几个。前面从 x 变成 y：中间身高是 x 到 y - 1 的，每人多一个
            // 后面从 y 变成 x：中间身高是 x + 1 到 y 的，每人多一个。最后的 1，是交换的这两个人自己
            int d = ask(l + 1, r - 1, y - 1) - ask(l + 1, r - 1, x - 1);
            d += ask(l + 1, r - 1, y) - ask(l + 1, r - 1, x) + 1;
            ans += a[l] < a[r] ? d : -d;  // 本来高的在前，就正好反过来，少这么多
            change(l, a[l], -1), change(r, a[r], -1);
            swap(a[l], a[r]);
            change(l, a[l], 1), change(r, a[r], 1);
        }
        cout << ans << "\n";
    }
    return 0;
}
