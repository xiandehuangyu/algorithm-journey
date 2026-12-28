// 有 T 个人。每个人做过 n 件坏事，每件坏事有一个罪恶值，一开始每件坏事自己是一个集合
// 后面有 m 件事，有三种：
// 2 a：第 a 件坏事的罪恶值变成 0
// 3 a b：第 a 件坏事在的集合里，罪恶值最大的那件（一样大，取编号小的），减去 b，减成负数就算 0
// 4 a b：第 a 件坏事在的集合，和第 b 件坏事在的集合，合成一个
// 一个集合只算里面最大的罪恶值，所有集合加起来，是这个人的罪恶值。最后按死亡方式 W 调整：
// W = 1：不变。W = 2：减去最大的那个集合。W = 3：再加一次最大的那个集合
// 结果是 0，打印 Gensokyo；大于 K，打印 Hell；其他的打印 Heaven。后面再打印这个罪恶值
// 对应原库：class154/Code02_Convict1.java、class154/Code02_Convict2.java
// 测试链接：https://www.luogu.com.cn/problem/P4971
//
// 输入：第一行 T、W、K（T 最大 30）。每个人：先是一行 n、m（最大 2×10^6），再是一行 n 个罪恶值，再是 m 行
// 输出：每个人打印一行
// 样例输入：
// 2 2 8
// 5 4
// 4 8 7 5 6
// 4 2 4
// 2 2
// 4 2 3
// 3 3 2
// 3 2
// 5 1 2
// 2 2
// 3 3 2
// 样例输出：
// Hell 9
// Gensokyo 0

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 2000005;

ll val[N];
int ls[N], rs[N], dist[N];
int up[N];  // 树上真正的父亲，头的父亲是 0。删中间的点要用
int fa[N];  // 并查集，走到头。题目只给第几件坏事，不说在哪个集合，所以要找

// 要读的数很多，一个人就可能有 800 万个，用 cin 太慢，自己一大块一大块地读
char buf[1 << 16];
int len, pos;
int getChar() {
    if (pos == len) {
        len = fread(buf, 1, sizeof(buf), stdin), pos = 0;
        if (len == 0) return -1;
    }
    return buf[pos++];
}
ll read() {
    int c = getChar();
    while (c < '0') c = getChar();
    ll x = 0;
    for (; c >= '0'; c = getChar()) x = x * 10 + c - '0';
    return x;
}

int find(int i) {
    while (fa[i] != i) i = fa[i] = fa[fa[i]];
    return i;
}

int merge(int i, int j) {
    if (!i || !j) return i + j;
    if (val[i] < val[j] || (val[i] == val[j] && i > j)) swap(i, j);  // 大的当头，一样大取编号小的
    rs[i] = merge(rs[i], j);
    up[rs[i]] = i;
    if (dist[ls[i]] < dist[rs[i]]) swap(ls[i], rs[i]);
    dist[i] = dist[rs[i]] + 1;
    fa[ls[i]] = fa[rs[i]] = i;
    return i;
}

// 第 i 件坏事减去 v，减成负数就算 0。i 在这一堆的哪里都行
// 值变小了，它的位置可能就不对了，所以先拿出来，改完再放回同一堆
void lower(int i, ll v) {
    int h = find(i), f = up[i], s = merge(ls[i], rs[i]);
    up[s] = f;  // 左右两堆合起来，顶替 i 的位置
    if (f) (ls[f] == i ? ls[f] : rs[f]) = s;
    else h = s;  // 拿走的就是头
    for (; f; f = up[f]) {
        if (dist[ls[f]] < dist[rs[f]]) swap(ls[f], rs[f]);
        if (dist[f] == dist[rs[f]] + 1) break;
        dist[f] = dist[rs[f]] + 1;
    }
    fa[s] = h;
    ls[i] = rs[i] = dist[i] = up[i] = 0;
    fa[i] = i;  // 可能还有别的点指着 i。没关系，i 马上就回到同一堆，从 i 还是能走到头
    val[i] = max(val[i] - v, 0LL);
    merge(h, i);
}

int main() {
    int t = read(), w = read();
    ll k = read();
    dist[0] = -1;
    while (t--) {
        int n = read(), m = read();
        for (int i = 1; i <= n; i++) {
            val[i] = read();
            fa[i] = i;
            ls[i] = rs[i] = dist[i] = up[i] = 0;
        }
        while (m--) {
            int op = read(), a = read();
            if (op == 2) {
                lower(a, val[a]);
            } else if (op == 3) {
                lower(find(a), read());
            } else {
                int x = find(a), y = find(read());
                if (x != y) merge(x, y);
            }
        }
        ll sum = 0, mx = 0;
        for (int i = 1; i <= n; i++)
            if (fa[i] == i) sum += val[i], mx = max(mx, val[i]);  // i 是头
        if (w == 2) sum -= mx;
        if (w == 3) sum += mx;
        cout << (sum == 0 ? "Gensokyo " : sum > k ? "Hell " : "Heaven ") << sum << "\n";
    }
}
