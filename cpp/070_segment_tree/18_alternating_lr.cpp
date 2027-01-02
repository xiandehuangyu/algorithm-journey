// n 个字符，一开始都是 L。每次把第 x 个反过来（L 变成 R，R 变成 L），然后问：最长的一段，要求挨着的两个都不一样，有多长
// 对应原库：class113/Code02_LongestAlternateSubstring.java
// 测试链接：https://www.luogu.com.cn/problem/P6492
//
// 输入：第一行 n 和 q（最大都是 200000）；下面 q 行，每行一个 x
// 输出：每次改完，输出一行
// 样例输入：
// 8 4
// 2
// 5
// 4
// 6
// 样例输出：
// 3
// 3
// 4
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
int n, q;
bool a[N];                                  // 0 是 L，1 是 R
int len[N << 2], pre[N << 2], suf[N << 2];  // 最长的有多长；从左头开始有多长；到右头为止有多长

void up(int i, int l, int r) {
    int L = i << 1, R = i << 1 | 1, mid = (l + r) >> 1;
    len[i] = max(len[L], len[R]);
    pre[i] = pre[L];
    suf[i] = suf[R];
    if (a[mid] == a[mid + 1]) return;  // 中间挨着的两个一样，接不上，左边右边各是各的
    len[i] = max(len[i], suf[L] + pre[R]);
    if (pre[L] == mid - l + 1) pre[i] += pre[R];
    if (suf[R] == r - mid) suf[i] += suf[L];
}

void build(int i, int l, int r) {
    if (l == r) {
        len[i] = pre[i] = suf[i] = 1;
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i, l, r);
}

// a[x] 已经改好了。只有一个字符的格子，不管是什么都是 1，不用动；上面的每一格要重新算
void change(int i, int l, int r, int x) {
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (x <= mid) change(i << 1, l, mid, x);
    else change(i << 1 | 1, mid + 1, r, x);
    up(i, l, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    build(1, 1, n);
    while (q--) {
        int x;
        cin >> x;
        a[x] = !a[x];
        change(1, 1, n, x);
        cout << len[1] << "\n";  // 问的是整个，第 1 格就是答案
    }
    return 0;
}
