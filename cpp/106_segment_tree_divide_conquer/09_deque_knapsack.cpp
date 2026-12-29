// 一排装备，每件有特征 w、战斗力 v。一开始是空的，一共 m 次操作，有五种：
// IF w v：最前面放一件；IG w v：最后面放一件
// DF：拿走最前面的一件；DG：拿走最后面的一件
// QU l r：挑几件（也可以一件都不挑），让特征加起来除以 p 的余数，在 l 到 r 之间。战斗力加起来最大是多少？
// 对应原库：class167/Code02_BlueMoon1.java、class167/Code02_BlueMoon2.java
// 测试链接：https://loj.ac/p/6515
//
// 输入：第一行一个数，是第几个测试点，用不到；第二行 m（最大 5 万）、p（最大 500）；
//       下面 m 行，每行一个操作，w 和 v 都在 0 到 10^9 之间，0 <= l <= r < p
// 输出：每个操作 QU，打印一行，做不到就打印 -1
// 样例输入：
// 0
// 11 10
// QU 0 0
// QU 1 9
// IG 14 7
// IF 3 5
// QU 0 9
// IG 1 8
// DF
// QU 0 4
// IF 1 2
// DG
// QU 2 9
// 样例输出：
// 0
// -1
// 12
// 8
// 9

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int M = 50005;

int m, p;
int w[M], v[M];    // 第几次放进来的，就叫第几件。w 只留余数
int ql[M], qr[M];  // 第 i 次要是问，问的是哪一段。不是问，ql[i] 就是 -1
ll ans[M];
vector<int> g[M << 2];

void add(int i, int l, int r, int x, int y, int id) {
    if (x <= l && r <= y) {
        g[i].push_back(id);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) add(i << 1, l, mid, x, y, id);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, id);
}

// d[j]：一路上遇到的装备里挑几件，余数正好是 j，战斗力最大是多少。挑不出来是 -1
void go(int i, int l, int r, vector<ll> d) {
    for (int id : g[i]) {
        vector<ll> t = d;  // 不挑这一件，就和原来一样
        for (int j = 0; j < p; j++)
            if (d[j] >= 0) t[(j + w[id]) % p] = max(t[(j + w[id]) % p], d[j] + v[id]);
        d = t;
    }
    if (l == r) {
        ans[l] = -1;
        if (ql[l] >= 0)
            for (int j = ql[l]; j <= qr[l]; j++) ans[l] = max(ans[l], d[j]);
        return;
    }
    int mid = (l + r) >> 1;
    go(i << 1, l, mid, d);
    go(i << 1 | 1, mid + 1, r, d);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int id;
    cin >> id >> m >> p;
    deque<int> q;  // 现在有哪几件，从前到后
    for (int i = 1; i <= m; i++) {
        string op;
        cin >> op;
        ql[i] = -1;
        if (op == "QU") cin >> ql[i] >> qr[i];
        if (op[0] == 'I') {
            cin >> w[i] >> v[i];
            w[i] %= p;
            if (op == "IF") q.push_front(i);
            else q.push_back(i);
        }
        if (op == "DF") add(1, 1, m, q.front(), i - 1, q.front()), q.pop_front();
        if (op == "DG") add(1, 1, m, q.back(), i - 1, q.back()), q.pop_back();
    }
    for (int i : q) add(1, 1, m, i, m, i);
    vector<ll> d(p, -1);
    d[0] = 0;  // 一件都不挑
    go(1, 1, m, d);
    for (int i = 1; i <= m; i++)
        if (ql[i] >= 0) cout << ans[i] << "\n";
    return 0;
}
