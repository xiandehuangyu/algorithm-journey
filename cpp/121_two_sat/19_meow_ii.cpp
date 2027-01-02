// 一行 4n 个数，1～n 每个都正好出现 4 次。能不能分成两份，从左到右看，两份一模一样
// 对应原库：class198/Code06_Meow_II_cpp_1.java、class198/Code06_Meow_II_java_1.java
// 对应原库：class198/Code06_Meow_II_cpp_2.java、class198/Code06_Meow_II_java_2.java
// 对应原库：class198/Code06_Meow_II_cpp_3.java、class198/Code06_Meow_II_java_3.java
// 测试链接：https://www.luogu.com.cn/problem/P9139
//
// 输入：第一行 n（最大 5 万）；第二行 4n 个数
// 输出：能，打印 Yes，再打印 4n 个 0 或者 1，说每个数分到哪一份，哪一种分法都可以；不能，打印 No
// 样例输入：
// 2
// 1 1 2 1 2 2 1 2
// 样例输出：
// Yes
// 01001011

#include <bits/stdc++.h>
using namespace std;

const int N = 50005, T = N * 75;

int n, tot;
vector<int> pos[N];  // pos[i]：数 i 出现的 4 个位置，从左到右
// 数 i 有两种配法。点 2i：第 1 个和第 3 个配，第 2 个和第 4 个配；点 2i + 1：第 1 个和第 2 个配，第 3 个和第 4 个配
vector<int> g[T];
int cur[T], dfn[T], low[T], tim, sta[T], top, belong[T], cnt;
struct Seg {
    int l, r, u;  // 一段，从 l 到 r。选了点 u，才有这一段
} q[N * 4];

// 选了 a，就一定要选 b。反过来，没选 b，就一定没选 a。这两条边，总是一起加
void add(int a, int b) {
    g[a].push_back(b);
    g[b ^ 1].push_back(a ^ 1);
}

// 和第 117 章一样，求强连通分量，自己开一个栈。走得到的先分好，belong 小
void tarjan(int s) {
    vector<int> path = {s};
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
        if (cur[u] < (int)g[u].size()) {
            int v = g[u][cur[u]++];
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

bool byL(const Seg& p, const Seg& o) { return p.l > o.l; }

// 进来的时候，按右端从小到大排着；出去的时候，变成按左端从大到小排着
void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    // 左半边的右端，都不比右半边的大。左端再比它大，就是被它包在里面
    int i = l, last = 0;
    for (int j = mid + 1; j <= r; j++) {
        for (; i <= mid && q[i].l > q[j].l; i++) {
            int c = ++tot;  // 这一格：从头看到这里，选过没有。选过，是点 2c；没选过，是点 2c + 1
            add(q[i].u, 2 * c);
            if (last) add(2 * last, 2 * c);
            last = c;
        }
        if (last) add(2 * last, q[j].u ^ 1);  // 被包住的，只要选过一个，就不能再选外面这一段
    }
    inplace_merge(q + l, q + mid + 1, q + r + 1, byL);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= 4 * n; i++) {
        int x;
        cin >> x;
        pos[x].push_back(i);
    }
    int k = 0;
    for (int i = 1; i <= n; i++) {
        vector<int>& p = pos[i];
        q[++k] = {p[0], p[2], 2 * i};
        q[++k] = {p[1], p[3], 2 * i};
        q[++k] = {p[0], p[1], 2 * i + 1};
        q[++k] = {p[2], p[3], 2 * i + 1};
    }
    sort(q + 1, q + k + 1, [](const Seg& p, const Seg& o) { return p.r < o.r; });
    tot = n;
    cdq(1, k);
    for (int u = 2; u <= 2 * tot + 1; u++)
        if (!dfn[u]) tarjan(u);
    for (int u = 2; u <= 2 * tot + 1; u += 2)
        if (belong[u] == belong[u + 1]) {
            cout << "No\n";
            return 0;
        }
    string ans(4 * n, '1');
    for (int i = 1; i <= n; i++) {
        vector<int>& p = pos[i];
        int j = belong[2 * i] < belong[2 * i + 1] ? 1 : 2;  // 两对里，靠左的是第 1 个，和第 2 个或者第 3 个
        ans[p[0] - 1] = ans[p[j] - 1] = '0';                // 每一对，左边的都分到 0 那一份
    }
    cout << "Yes\n" << ans << "\n";
    return 0;
}
