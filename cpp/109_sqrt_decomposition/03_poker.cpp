// n 个数，m 次操作：问第 l 个到第 r 个里面，第 k 小的数；或者第 l 个到第 r 个，都加上 k
// 对应原库：class173/Code01_Poker1.java、class173/Code01_Poker2.java
// 测试链接：https://www.luogu.com.cn/problem/P5356
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数；后面 m 行，有两种：
//       1 l r k：问第 l 个到第 r 个里面，第 k 小的数
//       2 l r k：第 l 个到第 r 个，都加上 k
//       一开始的数和 k，都在 -20000 到 20000 之间
// 输出：每问一行。没有第 k 小，就打印 -1
// 样例输入：
// 1 1
// 1
// 1 1 1 1
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, B = 400;

int n, m;
int a[N], s[N], tag[N / B + 1];  // 和题目 2 一样。最多加 10 万次，每次最多 2 万，int 放得下

void build(int k) {
    int l = k * B, r = min(n, l + B);
    copy(a + l, a + r, s + l);
    sort(s + l, s + r);
}

void add(int l, int r, int w) {
    for (int i = l; i <= r;)
        if (i % B == 0 && i + B - 1 <= r) {
            tag[i / B] += w;
            i += B;
        } else {
            a[i] += w;
            i++;
        }
    build(l / B);
    build(r / B);
}

// 第 l 个到第 r 个里面，有几个数不超过 c
int ask(int l, int r, int c) {
    int ans = 0;
    for (int i = l; i <= r;) {
        int x = c - tag[i / B];
        if (i % B == 0 && i + B - 1 <= r) {
            ans += upper_bound(s + i, s + i + B, x) - (s + i);
            i += B;
        } else {
            ans += a[i] <= x;
            i++;
        }
    }
    return ans;
}

int kth(int l, int r, int k) {
    if (k < 1 || k > r - l + 1) return -1;
    int lo = INT_MAX, hi = INT_MIN;  // 这一段里，最小的和最大的。答案就在它们中间
    for (int i = l; i <= r;) {
        int j = i % B == 0 && i + B - 1 <= r ? i + B - 1 : i;  // 整块的，开头最小，末尾最大
        lo = min(lo, (i < j ? s[i] : a[i]) + tag[i / B]);
        hi = max(hi, (i < j ? s[j] : a[i]) + tag[i / B]);
        i = j + 1;
    }
    while (lo < hi) {                  // 找最小的 c，使得不超过 c 的，至少有 k 个
        int mid = lo + (hi - lo) / 2;  // 不能写 (lo + hi) / 2：数有负的，会停不下来
        if (ask(l, r, mid) >= k) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int k = 0; k * B < n; k++) build(k);
    while (m--) {
        int op, l, r, k;
        cin >> op >> l >> r >> k;
        l--, r--;
        if (op == 1) cout << kth(l, r, k) << "\n";
        else add(l, r, k);
    }
    return 0;
}
