// 一棵有 n 个点的树，每个点上有一个大写字母。再给一个长 m 的单词。
// 从 x 走到 y，把路上的字母连起来，正好是这个单词重复几遍的，有几种走法？从 x 到 y 和从 y 到 x 算两种。
// 对应原库：class184/Code07_ModeString1.java、class184/Code07_ModeString2.java
// 测试链接：https://www.luogu.com.cn/problem/P4075
//
// 输入：第一行有几组（最多 10）；每组第一行 n m（都不小于 3，所有组的 n 加起来、m 加起来，都不超过 100 万），
//       第二行 n 个字母，后面 n - 1 行每行一条边，最后一行是单词
// 输出：每组一行
// 样例输入：
// 1
// 11 4
// IODSSDSOIOI
// 1 2
// 2 3
// 3 4
// 1 5
// 5 6
// 6 7
// 3 8
// 8 9
// 6 10
// 10 11
// SDOI
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

const int N = 1000005;
const ull P = (1ULL << 61) - 1;  // 哈希的写法，讲解在第 67 章
const ull B = mt19937_64(chrono::steady_clock::now().time_since_epoch().count())() % (P - 1000) + 500;

int n, m;
ll ans;
string a, word;  // 每个点上的字母，单词
int siz[N], fa[N], dep[N], q[N];
ull h[N];  // 从 c 走过来的字母，连起来的哈希值，后走到的在低位
bool del[N];
vector<int> g[N];
ull head[N], tail[N];  // 单词一直重复下去：最前面的 i 个字母，最后面的 i 个字母，倒过来读的和正着读的，哈希值
int cnt[N];            // cnt[r]：能当前半段，而且长度除以 m 余 r 的，有几个点

ull mul(ull x, ull y) {
    __int128 z = (__int128)x * y;
    ull r = (ull)(z >> 61) + (ull)(z & P);
    return r >= P ? r - P : r;
}

int walk(int s, int p, int e, ull x) {
    int len = 0;
    q[len++] = s, fa[s] = p, dep[s] = e, h[s] = (mul(x, B) + a[s]) % P;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (int v : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dep[v] = dep[u] + 1, h[v] = (mul(h[u], B) + a[v]) % P;
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s) {
    int len = walk(s, 0, 1, 0);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

// 从 s 走下去的点里，挑一个当 x，挑一个当 y，走到 c 再走出去，正好能接上的，有几种
ll pairs(int s, int p, int e, ull x) {
    int len = walk(s, p, e, x);
    for (int i = 0; i < len; i++) {
        int u = q[i];
        if (h[u] == head[dep[u]]) cnt[dep[u] % m]++;  // 从 u 走到 c，正好是开头的 dep[u] 个字母
    }
    ll res = 0;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        // 从 c 走到 u，正好是最后的 dep[u] 个字母。c 数了两次，所以两边的长度加起来，除以 m 要余 1
        if (h[u] == tail[dep[u]]) res += cnt[(m + 1 - dep[u] % m) % m];
    }
    for (int i = 0; i < len; i++) cnt[dep[q[i]] % m] = 0;
    return res;
}

void solve(int s) {
    int c = centroid(s);
    del[c] = true;
    ans += pairs(c, 0, 1, 0);
    for (int v : g[c]) {
        if (del[v]) continue;
        ans -= pairs(v, c, 2, a[c]);
        solve(v);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> m >> a;
        a = " " + a;
        for (int i = 1; i <= n; i++) g[i].clear(), del[i] = false;
        for (int i = 1; i < n; i++) {
            int x, y;
            cin >> x >> y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        cin >> word;
        ull w = 1;  // B 的 i 次方
        for (int i = 0; i < n; i++) {
            head[i + 1] = (head[i] + mul(w, word[i % m])) % P;
            tail[i + 1] = (tail[i] + mul(w, word[m - 1 - i % m])) % P;
            w = mul(w, B);
        }
        ans = 0;
        solve(1);
        cout << ans << "\n";
    }
    return 0;
}
