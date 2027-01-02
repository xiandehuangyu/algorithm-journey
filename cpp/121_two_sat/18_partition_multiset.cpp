// 有 n 个数，从左到右，每个都要放进 a 或者 b。v 要放进 a，前面放进 a 的，就不能有不超过 v - k 的；
// v 要放进 b，前面放进 b 的，就不能有不小于 v + k 的。还有 m 对，每一对不能放在一起。k 最小是几
// 对应原库：class198/Code05_Partition_Multiset_cpp_1.java、class198/Code05_Partition_Multiset_java_1.java
// 对应原库：class198/Code05_Partition_Multiset_cpp_2.java、class198/Code05_Partition_Multiset_java_2.java
// 对应原库：class198/Code05_Partition_Multiset_cpp_3.java、class198/Code05_Partition_Multiset_java_3.java
// 测试链接：https://www.luogu.com.cn/problem/P7477
//
// 输入：第一行 n、m（最大都是 2 万）；第二行 n 个数（最大 10^9）；后面 m 行，每行两个位置，不一样
// 输出：最小的 k。k 多大都做不到，打印 -1
// 样例输入：
// 10 3
// 1 3 4 3 8 2 3 4 5 6
// 2 3
// 6 7
// 1 9
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 20005, T = N * 62, E = N * 180;

int n, m, h[N], x[N], y[N], tot;
vector<int> s;  // 出现过的数，从小到大排好，一样的只留一个
// 第 i 个数放进 a，是点 2i；放进 b，是点 2i + 1。
// 图要拆了重建几十次，所以用第 41 章的链式前向星：清空只要把 head 归零，比 vector 快得多
int head[T], nxt[E], to[E], edges;
int cur[T], dfn[T], low[T], tim, sta[T], top, belong[T], cnt;
int A[N], B[N];  // 两个树状数组，一个管放进 a 的，一个管放进 b 的。记的是每一格，现在用的是哪一版

// 选了 a，就一定要选 b。反过来，没选 b，就一定没选 a。这两条边，总是一起加
void add(int a, int b) {
    nxt[++edges] = head[a], to[edges] = b, head[a] = edges;
    nxt[++edges] = head[b ^ 1], to[edges] = a ^ 1, head[b ^ 1] = edges;
}

// 和第 117 章一样，求强连通分量，自己开一个栈。走得到的先分好，belong 小
void tarjan(int st) {
    vector<int> path = {st};
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
            cur[u] = head[u];
        }
        if (cur[u]) {
            int v = to[cur[u]];
            cur[u] = nxt[cur[u]];
            if (!dfn[v]) path.push_back(v);
            else if (!belong[v]) low[u] = min(low[u], dfn[v]);
            continue;
        }
        if (dfn[u] == low[u]) {
            cnt++;
            int v;
            do {
                v = sta[top--];
                belong[v] = cnt;
            } while (v != u);
        }
        path.pop_back();
        if (!path.empty()) low[path.back()] = min(low[path.back()], low[u]);
    }
}

// 点 u 来了，排在第 p 个位置。管着 p 的每一格，都放新的一版：到现在为止，这一格里选过没有。
// 第 c 格，选过，是点 2c；没选过，是点 2c + 1
void put(int now[], int p, int u) {
    for (; p <= (int)s.size(); p += p & -p) {
        int c = ++tot;
        add(u, 2 * c);                       // 选了 u，这一格里就选过了
        if (now[p]) add(2 * now[p], 2 * c);  // 上一版就选过了，这一版也是选过
        now[p] = c;
    }
}

// 前 p 个位置里，只要选过一个，就不能再选 u
void ban(int now[], int p, int u) {
    for (; p; p -= p & -p)
        if (now[p]) add(2 * now[p], u ^ 1);
}

bool check(int k) {
    for (int u = 0; u < T; u++) head[u] = dfn[u] = belong[u] = 0;
    memset(A, 0, sizeof A);
    memset(B, 0, sizeof B);
    tim = cnt = edges = 0;
    tot = n;  // 前 n 个是原来的数，后面的都是格子
    for (int i = 1; i <= m; i++) {
        add(2 * x[i], 2 * y[i] + 1);  // 一个放进 a，另一个就要放进 b
        add(2 * x[i] + 1, 2 * y[i]);  // 一个放进 b，另一个就要放进 a
    }
    int len = s.size();
    for (int i = 1; i <= n; i++) {
        int small = upper_bound(s.begin(), s.end(), h[i] - k) - s.begin();  // 不超过 h[i] - k 的，有几个
        int big = s.end() - lower_bound(s.begin(), s.end(), h[i] + k);      // 不小于 h[i] + k 的，有几个
        ban(A, small, 2 * i);
        ban(B, big, 2 * i + 1);
        int p = lower_bound(s.begin(), s.end(), h[i]) - s.begin() + 1;
        put(A, p, 2 * i);                // a 要看小的，从小到大排
        put(B, len - p + 1, 2 * i + 1);  // b 要看大的，从大到小排，也成了看前几个
    }
    for (int u = 2; u <= 2 * tot + 1; u++)
        if (!dfn[u]) tarjan(u);
    for (int u = 2; u <= 2 * tot + 1; u += 2)
        if (belong[u] == belong[u + 1]) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> h[i];
        s.push_back(h[i]);
    }
    for (int i = 1; i <= m; i++) cin >> x[i] >> y[i];
    sort(s.begin(), s.end());
    s.erase(unique(s.begin(), s.end()), s.end());
    int l = 0, r = s.back() - s[0] + 1;  // k 比最大的减最小的还大，就只剩下那 m 对要管了
    if (!check(r)) {
        cout << -1 << "\n";
        return 0;
    }
    while (l < r) {
        int mid = (l + r) / 2;
        if (check(mid)) r = mid;
        else l = mid + 1;
    }
    cout << l << "\n";
    return 0;
}
