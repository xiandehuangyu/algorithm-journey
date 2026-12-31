// 一棵二叉树，每个点要么是叶子，要么左右孩子都有。n 个叶子上写着 1 到 n，每个数正好一次。
// 可以选一些点，把它的左右两边换过来。从左到右写下叶子上的数，逆序对最少能有几对？
// 对应原库：class181/Code05_MinimizeInversion1.java、class181/Code05_MinimizeInversion2.java
// 测试链接：https://www.luogu.com.cn/problem/P3521
//
// 输入：第一行 n（最大 20 万）；后面一行一个数，按"自己、左边、右边"的先后：不是叶子写 0，是叶子写它的数
// 输出：一个数
// 样例输入：
// 3
// 0
// 0
// 3
// 1
// 2
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 200005, T = N * 19;  // 一个叶子一条线，最多 19 格

int stk[N], tp;                 // 等着的点：0 表示左边还没读完；不是 0，是左边合好的那棵线段树
int ls[T], rs[T], cnt[T], tot;  // cnt[i]：这一格管着一段数值，里面有几个叶子
ll keep, turn;                  // 左边一个、右边一个：不换的话有几对逆序，换了有几对

int build(int l, int r, int x) {
    int i = ++tot;
    cnt[i] = 1;
    if (l == r) return i;
    int mid = (l + r) / 2;
    if (x <= mid) ls[i] = build(l, mid, x);
    else rs[i] = build(mid + 1, r, x);
    return i;
}

// p 是左边的树，q 是右边的树。合并的时候，顺便数逆序对
int merge(int p, int q) {
    if (!p || !q) return p + q;           // 有一边没有数，这一格里没有新的对
    keep += (ll)cnt[rs[p]] * cnt[ls[q]];  // 左边的在大的一半，右边的在小的一半：不换，就是逆序对
    turn += (ll)cnt[ls[p]] * cnt[rs[q]];  // 反过来：换了，才是逆序对。都在同一半的，往下走再数
    cnt[p] += cnt[q];
    ls[p] = merge(ls[p], ls[q]);
    rs[p] = merge(rs[p], rs[q]);
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    ll ans = 0;
    while (true) {
        int x;
        cin >> x;
        if (x == 0) {  // 不是叶子：先等着，左边还没读
            stk[++tp] = 0;
            continue;
        }
        int i = build(1, n, x);  // i 是手里刚做好的一棵
        while (tp && stk[tp]) {  // 等着的那个点，左边早就好了，那手里的就是右边：可以合并了
            keep = turn = 0;
            i = merge(stk[tp--], i);
            ans += min(keep, turn);  // 换不换，只影响左边一个、右边一个的对。哪个少就选哪个
        }
        if (tp == 0) break;  // 没有等着的了，整棵树都读完了
        stk[tp] = i;         // 手里的是左边，放好，去读右边
    }
    cout << ans << "\n";
    return 0;
}
