// n 个城市，m 条路，每条路有颜色 c，还有炸掉它要的时间 t。选一些路同时炸掉，炸掉的路，两两不能有公共的城市；
// 剩下的路里，颜色一样的，两两也不能有公共的城市。花的时间是炸掉的路里最大的 t，最小是多少
// 对应原库：class197/Code01_Mafia1.java、class197/Code01_Mafia2.java
// 测试链接：https://www.luogu.com.cn/problem/CF587D、https://codeforces.com/problemset/problem/587/D
//
// 输入：第一行 n、m（最大 5 万）；后面 m 行，每行 v u c t
// 输出：做不到，打印 No；做得到，第一行打印 Yes，第二行打印最小的时间、炸几条，第三行打印炸哪几条，随便哪一种都行
// 样例输入：
// 5 7
// 2 1 3 7
// 3 1 1 6
// 5 4 1 8
// 4 5 1 1
// 3 2 2 3
// 4 5 2 5
// 2 3 2 4
// 样例输出：
// Yes
// 3 2
// 4 5

#include <bits/stdc++.h>
using namespace std;

const int N = 50005, T = N * 10;

int n, m, c[N], t[N], tot;
vector<int> road[N];  // 每个城市，连着哪几条路
vector<int> g[T];     // 炸掉第 i 条路，是点 2i；留下，是点 2i + 1
int cur[T], dfn[T], low[T], tim, sta[T], top, belong[T], cnt;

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

// v 里的这些点，最多选一个。每个点再配一格：看到这里，选过没有
void only(const vector<int>& v) {
    int last = 0;
    for (int x : v) {
        int now = ++tot;
        add(x, 2 * now);
        if (last) {
            add(2 * last, 2 * now);
            add(2 * last, x ^ 1);
        }
        last = now;
    }
}

// 只炸时间不超过 lim 的路，能不能做到
bool check(int lim) {
    for (int i = 1; i <= m; i++)
        if (t[i] > lim) g[2 * i].push_back(2 * i + 1);  // 不能炸：让"炸掉"变成矛盾
    for (int u = 2; u <= 2 * tot + 1; u++) cur[u] = dfn[u] = belong[u] = 0;
    tim = cnt = 0;
    for (int u = 2; u <= 2 * tot + 1; u++)
        if (!dfn[u]) tarjan(u);
    for (int i = 1; i <= m; i++)
        if (t[i] > lim) g[2 * i].pop_back();  // 下次 lim 就不一样了，这条边拿掉
    for (int u = 2; u <= 2 * tot + 1; u += 2)
        if (belong[u] == belong[u + 1]) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    vector<int> val = {0};  // 答案只可能是 0（一条都不炸），或者是哪一条路的 t
    for (int i = 1; i <= m; i++) {
        int v, u;
        cin >> v >> u >> c[i] >> t[i];
        road[v].push_back(i);
        road[u].push_back(i);
        val.push_back(t[i]);
    }
    tot = m;
    for (int v = 1; v <= n; v++) {
        vector<int>& e = road[v];
        vector<int> bomb;
        for (int i : e) bomb.push_back(2 * i);
        only(bomb);  // 连着这个城市的路，最多炸一条
        sort(e.begin(), e.end(), [](int i, int j) { return c[i] < c[j]; });
        for (int l = 0, r = 0; l < (int)e.size(); l = r) {
            vector<int> keep;
            while (r < (int)e.size() && c[e[r]] == c[e[l]]) keep.push_back(2 * e[r++] + 1);
            only(keep);  // 颜色一样的这几条，最多留一条
        }
    }
    sort(val.begin(), val.end());
    if (!check(val[m])) {
        cout << "No\n";
        return 0;
    }
    int l = 0, r = m;
    while (l < r) {
        int mid = (l + r) / 2;
        if (check(val[mid])) r = mid;
        else l = mid + 1;
    }
    check(val[l]);  // belong 里是最后猜的那一次，不一定是答案，所以用答案再算一遍
    vector<int> ans;
    for (int i = 1; i <= m; i++)
        if (belong[2 * i] < belong[2 * i + 1]) ans.push_back(i);
    cout << "Yes\n" << val[l] << " " << ans.size() << "\n";
    for (int i : ans) cout << i << " ";
    cout << "\n";
    return 0;
}
