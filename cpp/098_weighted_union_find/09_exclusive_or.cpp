// 有 n 个数，编号 0 到 n-1，不知道是多少。一共 m 行，有三种：
// I p v：第 p 个数是 v
// I p q v：第 p 个数异或第 q 个数，等于 v
// Q k p1 … pk：这 k 个数全部异或起来是多少？算不出来，打印 I don't know.
// 第 s 句 I 开头的话，和前面的矛盾，就打印 The first s facts are conflicting.，这一组后面的都不用管
// 对应原库：class156/Code09_ExclusiveOR.java
// 测试链接：https://www.luogu.com.cn/problem/UVA12232
// 测试链接：https://acm.hdu.edu.cn/showproblem.php?pid=3234
//
// 输入：有很多组，每组第一行 n（最大 2 万）、m（最大 4 万），后面 m 行（k 最大 15，v 小于 2^20）。0 0 表示没有了
// 输出：每组先打印 Case 几:，再打印答案，最后空一行
// 样例输入：
// 2 6
// I 0 1 3
// Q 1 0
// Q 2 1 0
// I 0 2
// Q 1 1
// Q 1 0
// 3 3
// I 0 1 6
// I 0 2 2
// Q 2 1 2
// 2 4
// I 0 1 7
// Q 2 0 1
// I 0 1 8
// Q 2 0 1
// 0 0
// 样例输出：
// Case 1:
// I don't know.
// 3
// 1
// 2
//
// Case 2:
// 4
//
// Case 3:
// 7
// The first 2 facts are conflicting.
//

#include <bits/stdc++.h>
using namespace std;

const int N = 20005;

int n, m;
int fa[N];
int dist[N];  // 第 i 个数异或第 fa[i] 个数，等于多少

int find(int i) {
    if (fa[i] == i) return i;
    int f = fa[i];
    fa[i] = find(f);
    dist[i] ^= dist[f];
    return fa[i];
}

// 第 l 个数异或第 r 个数，等于 v。和以前说的矛盾，返回 false
bool say(int l, int r, int v) {
    int lf = find(l), rf = find(r);
    if (lf == rf) return (dist[l] ^ dist[r]) == v;
    if (lf == n) swap(lf, rf);  // n 号要一直当头。异或不分方向，换过来，下面的式子不用变
    fa[lf] = rf;
    dist[lf] = dist[l] ^ v ^ dist[r];
    return true;
}

// 这几个数全部异或起来，算不出来返回 -1
int ask(const vector<int>& a) {
    map<int, int> cnt;  // 每个头下面，问了几个
    int ans = 0;
    for (int x : a) cnt[find(x)]++, ans ^= dist[x];
    for (auto [h, c] : cnt)
        if (c % 2 == 1 && h != n) return -1;  // 奇数个，头消不掉，又不知道头是几
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int t = 1; cin >> n >> m && (n || m); t++) {
        cout << "Case " << t << ":\n";
        for (int i = 0; i <= n; i++) fa[i] = i, dist[i] = 0;  // 多一个 n 号，它就是 0
        int s = 0;                                            // 说了几句
        bool bad = false;                                     // 已经矛盾了
        while (m--) {
            string line, op;
            getline(cin >> ws, line);  // 一行里有几个数不一定，整行读进来再拆开
            stringstream in(line);
            in >> op;
            vector<int> a;
            for (int x; in >> x;) a.push_back(x);
            if (bad) continue;  // 不用管了，可是还要读完
            if (op == "I") {
                s++;
                // 只有两个数：第 p 个数是 v，就是它异或 0 等于 v
                bool ok = a.size() == 2 ? say(a[0], n, a[1]) : say(a[0], a[1], a[2]);
                if (!ok) bad = true, cout << "The first " << s << " facts are conflicting.\n";
            } else {
                a.erase(a.begin());  // 第一个数是 k，后面才是编号
                int x = ask(a);
                if (x < 0) cout << "I don't know.\n";
                else cout << x << "\n";
            }
        }
        cout << "\n";
    }
    return 0;
}
