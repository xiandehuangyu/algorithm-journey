// n 座城市，m 条公路，每条路上写着一个很长的二进制数（最多 1000 位）。公路一直都在，而且所有的城市都连在一起
// 还有一些铁路，也写着这样的数。一共 q 次操作，有三种：
// Add x y z：在 x 和 y 之间修一条铁路，写着 z。第几个修的，就叫第几号
// Cancel k：第 k 号铁路没有了
// Change k z：第 k 号铁路上写的数，改成 z
// 从 1 号城市出发，随便走，最后回到 1 号，路上的数全部异或起来，最大是多少？一开始问一次，每次操作以后再问一次
// 对应原库：class167/Code05_EightVerticalHorizontal1.java、class167/Code05_EightVerticalHorizontal2.java
// 测试链接：https://www.luogu.com.cn/problem/P3733
//
// 输入：第一行 n、m（最大都是 500）、q（最大 1000）；下面 m 行，每行两个城市和路上的数；
//       下面 q 行，每行一个操作。数都是二进制，从高位写到低位。Add 最多 550 次
// 输出：q + 1 行，每行一个二进制数，前面不要多余的 0
// 样例输入：
// 4 4 3
// 1 2 1110
// 1 3 10
// 2 4 1110
// 2 3 100
// Add 3 4 11
// Change 1 101
// Cancel 1
// 样例输出：
// 1000
// 1001
// 1111
// 1000

#include <bits/stdc++.h>
using namespace std;

const int N = 505, Q = 1005, B = 1000;
typedef bitset<B> bits;

int n, m, q;
vector<pair<int, bits>> e[N];
bits p[N];  // p[u]：从 1 走公路到 u，路上的数异或起来
bool vis[N];

int x[Q], y[Q], id[Q];  // 第 k 号铁路的两头；它现在的数，是第 id[k] 次写上去的，0 是没有了
bits v[Q];              // v[i]：第 i 次写上去的数，配成一个圈，转一圈是多少
bits ans[Q];
vector<int> g[Q << 2];

bits b[B];        // 线性基。b[i]：最高的 1 在第 i 位的那一个
vector<int> pos;  // 每放进去一个数，记下放在了第几位

// 从 1 开始，沿着公路走到每一座城市
void walk() {
    vector<int> c = {1};
    vis[1] = true;
    for (int i = 0; i < (int)c.size(); i++) {
        int u = c[i];
        for (auto& [to, z] : e[u])
            if (!vis[to]) {
                vis[to] = true;
                p[to] = p[u] ^ z;
                c.push_back(to);
            }
    }
}

void insert(bits z) {
    for (int i = B - 1; i >= 0; i--) {
        if (!z[i]) continue;
        if (!b[i][i]) {  // 第 i 位还是空的
            b[i] = z;
            pos.push_back(i);
            return;
        }
        z ^= b[i];
    }
}

bits best() {
    bits s;
    for (int i = B - 1; i >= 0; i--)
        if (!s[i]) s ^= b[i];  // 这一位是 0，有能把它变成 1 的，就异或上去
    return s;
}

void add(int i, int l, int r, int from, int to, int k) {
    if (from <= l && r <= to) {
        g[i].push_back(k);
        return;
    }
    int mid = (l + r) >> 1;
    if (from <= mid) add(i << 1, l, mid, from, to, k);
    if (to > mid) add(i << 1 | 1, mid + 1, r, from, to, k);
}

void go(int i, int l, int r) {
    size_t old = pos.size();
    for (int k : g[i]) insert(v[k]);
    if (l == r) {
        ans[l] = best();
    } else {
        int mid = (l + r) >> 1;
        go(i << 1, l, mid);
        go(i << 1 | 1, mid + 1, r);
    }
    // 放进去一个数，只改了一个空的位置，别的都没有动。所以退的时候，把那个位置清空就行
    while (pos.size() > old) b[pos.back()].reset(), pos.pop_back();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> q;
    vector<tuple<int, int, bits>> road(m);
    for (auto& [s, t, z] : road) {
        cin >> s >> t >> z;
        e[s].push_back({t, z});
        e[t].push_back({s, z});
    }
    walk();
    for (auto& [s, t, z] : road) insert(p[s] ^ z ^ p[t]);  // 公路一直都在，先放进去，不用退
    ans[0] = best();
    int cnt = 0;
    for (int i = 1; i <= q; i++) {
        string op;
        int k;
        cin >> op;
        if (op == "Add") {
            k = ++cnt;
            cin >> x[k] >> y[k];
        } else {
            cin >> k;
            add(1, 1, q, id[k], i - 1, id[k]);  // 原来的数，到上一次为止
            id[k] = 0;
        }
        if (op != "Cancel") {
            cin >> v[i];
            v[i] ^= p[x[k]] ^ p[y[k]];  // 从 1 走到 x，走过铁路到 y，再从 y 回到 1
            id[k] = i;
        }
    }
    for (int k = 1; k <= cnt; k++)
        if (id[k]) add(1, 1, q, id[k], q, id[k]);
    if (q > 0) go(1, 1, q);
    for (int i = 0; i <= q; i++) {
        string s = ans[i].to_string();
        size_t j = s.find('1');
        cout << (j == string::npos ? "0" : s.substr(j)) << "\n";
    }
    return 0;
}
