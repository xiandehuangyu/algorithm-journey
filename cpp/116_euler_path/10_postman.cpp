// 一座城，n 个路口，m 条街，街是单向的，同样的街没有两条。邮递员从 1 出发，每条街正好走一次，最后回到 1。
// 还有 t 条规定，每条是几个路口，路线里要有一段，正好是依次走过这几个路口，中间不能插别的。
// 有这样的路线，打印 TAK 和一种路线；没有就打印 NIE
// 对应原库：class188/Code10_Postman1.java、class188/Code10_Postman2.java
// 测试链接：https://www.luogu.com.cn/problem/P3443
//
// 输入：第一行 n（最大 5 万）、m（最大 20 万）；后面 m 行，每行 a b：一条从 a 到 b 的街；
//       再一行 t（最大 1 万）；后面 t 行，每行先是有几个路口，再是这几个路口，一共最多 100 万个
// 输出：TAK，再 m + 1 行，依次走到哪些路口；或者 NIE
// 样例输入：
// 6 10
// 1 5
// 1 3
// 4 1
// 6 4
// 3 6
// 3 4
// 4 3
// 5 6
// 6 2
// 2 1
// 4
// 3 1 5 6
// 3 3 4 3
// 4 4 3 6 4
// 3 5 6 2
// 样例输出：
// TAK
// 1
// 5
// 6
// 2
// 1
// 3
// 4
// 3
// 6
// 4
// 1

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 50005, M = 200005;

int n, m, t;
int a[M], b[M];
unordered_map<ll, int> id;  // 从 x 到 y 的街，是第几条
int pre[M], nxt[M];         // 规定了紧挨在前面、紧跟在后面的，是哪条街。0 就是没有规定
int tail[M];                // 从这条街开始的一串，最后是哪条街
int d[N];                   // 出去几条，减去进来几条
vector<int> g[N];           // 从这个路口开始的，有哪几串。一串用它的第一条街来记
int cur[N];
vector<int> path;

// 读进所有的规定，把要连着走的街串起来。做不到就返回 false
bool readRules() {
    cin >> t;
    while (t--) {
        int k, x, y, last = 0;
        cin >> k >> x;
        while (--k) {
            cin >> y;
            auto it = id.find((ll)x * N + y);
            if (it == id.end()) return false;  // 没有这条街
            int e = it->second;
            if (last) {
                if (nxt[last] && nxt[last] != e) return false;  // 一条街后面，只能跟着一条
                if (pre[e] && pre[e] != last) return false;     // 前面也只能有一条
                nxt[last] = e, pre[e] = last;
            }
            last = e, x = y;
        }
    }
    return true;
}

void walk(int s) {
    vector<pair<int, int>> st = {{s, 0}};  // {走到哪个路口，是走哪一串过来的}
    while (!st.empty()) {
        auto [u, e] = st.back();
        if (cur[u] < (int)g[u].size()) {
            int i = g[u][cur[u]++];
            st.push_back({b[tail[i]], i});  // 一口气走到这一串的最后
        } else {
            if (e) path.push_back(e);
            st.pop_back();
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> a[i] >> b[i];
        id[(ll)a[i] * N + b[i]] = i;
        d[a[i]]++, d[b[i]]--;
    }
    bool ok = readRules() && count(d, d + N, 0) == N;  // 要回到出发的地方，每个路口进出都要一样多
    vector<int> ans = {1};
    if (ok) {
        for (int i = 1; i <= m; i++)
            if (!pre[i]) {  // 前面没有规定的，才是一串的开头
                int e = i;
                while (nxt[e]) e = nxt[e];
                tail[i] = e;
                g[a[i]].push_back(i);
            }
        walk(1);
        for (int i = path.size() - 1; i >= 0; i--)
            for (int e = path[i]; e; e = nxt[e]) ans.push_back(b[e]);  // 一串再拆开，变回一条一条的街
    }
    // 街没走完：图分成了几块；或者规定绕成了圈，没有开头，那几条街根本没有放进 g
    if ((int)ans.size() != m + 1) {
        cout << "NIE\n";
        return 0;
    }
    cout << "TAK\n";
    for (int x : ans) cout << x << "\n";
    return 0;
}
