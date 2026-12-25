// 一棵有 n 个点的树，1 号是根，每个点上有一个小写字母。每次问：从 a 走到 b，把路上的字母连起来，是不是回文？
// 对应原库：class119/Code05_PathPalindrome.java
// 测试链接：https://ac.nowcoder.com/acm/contest/78807/G
//
// 输入：第一行 n（最大 100000）；第二行 n 个字母，连在一起；第三行 n 个数，是每个点的父亲，1 号的父亲是 0；
//       第四行 m（最大 100000）；下面 m 行，每行 a b
// 输出：m 行，是就输出 YES，不是就输出 NO
// 样例输入：
// 9
// cbbcaabba
// 0 1 1 2 2 3 4 4 7
// 3
// 9 5
// 9 6
// 9 8
// 样例输出：
// YES
// YES
// NO

#include <bits/stdc++.h>
using namespace std;

// P、B、mul 是固定的写法，讲解在第 67 章
typedef unsigned long long ull;
const ull P = (1ULL << 61) - 1;
ull B = mt19937_64(chrono::steady_clock::now().time_since_epoch().count())() % (P - 1000) + 500;

ull mul(ull a, ull b) {
    __int128 x = (__int128)a * b;
    ull r = (ull)(x >> 61) + (ull)(x & P);
    return r >= P ? r - P : r;
}

const int N = 100005, H = 17;
string s;
vector<int> g[N];
int dep[N], to[N][H];
ull pw[N];    // pw[i]：B 的 i 次方
ull down[N];  // 从根往下读到 u，读出来的一串，哈希值是多少
ull up[N];    // 从 u 往上读到根

void build(int root) {
    vector<int> q = {root};
    dep[root] = 1;
    down[root] = up[root] = s[root];
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (int p = 1; p < H; p++) to[u][p] = to[to[u][p - 1]][p - 1];
        for (int v : g[u]) {
            to[v][0] = u;
            dep[v] = dep[u] + 1;
            down[v] = (mul(down[u], B) + s[v]) % P;       // v 接在最后面
            up[v] = (mul(s[v], pw[dep[u]]) + up[u]) % P;  // v 放在最前面，它后面有 dep[u] 个字母
            q.push_back(v);
        }
    }
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int p = 0; p < H; p++)
        if (d >> p & 1) a = to[a][p];
    if (a == b) return a;
    for (int p = H - 1; p >= 0; p--)
        if (to[a][p] != to[b][p]) {
            a = to[a][p];
            b = to[b][p];
        }
    return to[a][0];
}

// 从 a 走到 b，读出来的一串的哈希值，后面多补了 dep[f] 个 0。x 是最近公共祖先
ull go(int a, int b, int x) {
    int f = to[x][0], k = dep[b] - dep[x];
    ull p1 = (up[a] + P - up[f]) % P;                  // 从 a 往上读到 x。f 再往上的字母都减成了 0，所以后面有 dep[f] 个 0
    ull p2 = (down[b] + P - mul(down[x], pw[k])) % P;  // 从 x 的下面，往下读到 b，一共 k 个字母
    return (mul(p1, pw[k]) + mul(p2, pw[dep[f]])) % P;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> s;
    s = " " + s;  // 让第 1 个字母的位置是 1
    for (int i = 1; i <= n; i++) {
        int f;
        cin >> f;
        g[f].push_back(i);
    }
    pw[0] = 1;
    for (int i = 1; i <= n; i++) pw[i] = mul(pw[i - 1], B);
    build(1);
    cin >> m;
    while (m--) {
        int a, b, x;
        cin >> a >> b;
        x = lca(a, b);
        // 正着读和倒着读，后面补的 0 一样多，所以可以直接比
        cout << (go(a, b, x) == go(b, a, x) ? "YES" : "NO") << "\n";
    }
    return 0;
}
