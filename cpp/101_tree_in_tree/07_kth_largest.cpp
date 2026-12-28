// 有 n 个袋子，一开始都是空的。m 次操作：往第 l 个到第 r 个袋子里，各放一个数 c；
// 或者把第 l 个到第 r 个袋子里的数全都倒在一起，问第 c 大的是几（一样的数，有几个算几个）
// 对应原库：class160/Code02_QueryKthMaximum1.java、class160/Code02_QueryKthMaximum2.java
// 测试链接：https://www.luogu.com.cn/problem/P3332
//
// 输入：第一行 n、m（最大都是 5 × 10^4）；后面 m 行，每行四个数 op、l、r、c
//       op 是 1：各放一个 c，c 在 -n 到 n 之间；op 是 2：问第 c 大的，一定有
// 输出：每次问，打印一行
// 样例输入：
// 2 5
// 1 1 2 1
// 1 1 2 2
// 2 1 1 2
// 2 1 1 1
// 2 1 2 3
// 样例输出：
// 1
// 2
// 1

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 50005, T = 22000000;

int n, m;
int root[N * 8];  // 外面是线段树，管数值（-n 到 n，加上 n 变成 0 到 2n）；每一格里再放一棵线段树，管袋子
int ls[T], rs[T], tot;
int tag[T];  // 这一段的每个袋子，都多了 tag 个数。一直记在这里，不往下还
ll sum[T];   // 这一段的袋子里，一共有几个数。自己和下面的 tag 都算进来了

// 里面的一棵树：第 x 个到第 y 个袋子，各多了一个数
void innerAdd(int& i, int l, int r, int x, int y) {
    if (!i) i = ++tot;
    sum[i] += min(r, y) - max(l, x) + 1;
    if (x <= l && r <= y) {
        tag[i]++;
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) innerAdd(ls[i], l, mid, x, y);
    if (y > mid) innerAdd(rs[i], mid + 1, r, x, y);
}

// 里面的一棵树：第 x 个到第 y 个袋子里，一共有几个数
ll innerAsk(int i, int l, int r, int x, int y) {
    if (!i) return 0;
    if (x <= l && r <= y) return sum[i];
    int mid = (l + r) / 2;
    ll ans = (ll)tag[i] * (min(r, y) - max(l, x) + 1);  // 这里的 tag 没有往下还，下面的都不知道，在这里补上
    if (x <= mid) ans += innerAsk(ls[i], l, mid, x, y);
    if (y > mid) ans += innerAsk(rs[i], mid + 1, r, x, y);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    while (m--) {
        ll op, x, y, c;
        cin >> op >> x >> y >> c;
        int i = 1, l = 0, r = 2 * n;
        if (op == 1) {
            c += n;
            while (l < r) {
                int mid = (l + r) / 2;
                if (c <= mid) i = i * 2, r = mid;  // 问的时候只看大的一半，小的一半不用放，省一半内存
                else i = i * 2 + 1, l = mid + 1, innerAdd(root[i], 1, n, x, y);
            }
        } else {
            while (l < r) {
                int mid = (l + r) / 2;
                ll k = innerAsk(root[i * 2 + 1], 1, n, x, y);  // 大的那一半数值，有几个
                if (c <= k) i = i * 2 + 1, l = mid + 1;
                else c -= k, i = i * 2, r = mid;
            }
            cout << l - n << "\n";
        }
    }
    return 0;
}
