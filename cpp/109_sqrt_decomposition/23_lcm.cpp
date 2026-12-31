// n 个点，m 条边，每条边上的数都是 2^a * 3^b。q 次问：从 u 到 v，有没有一条路，
// 路上所有的数的最小公倍数，正好是 2^a * 3^b。一条边可以走好几次，至少要走一条边
// 对应原库：class174/Code05_Lcm1.java、class174/Code05_Lcm2.java
// 测试链接：https://www.luogu.com.cn/problem/P3247
//
// 输入：第一行 n（最大 5 万）、m（最大 10^5）；后面 m 行，每行 u、v、a、b，是一条边
//       然后是 q（最大 5 万）；后面 q 行，每行 u、v、a、b，是一次问。a、b 都在 0 到 10^9 之间
// 输出：每问一行，有就是 Yes，没有就是 No
// 样例输入：
// 4 5
// 1 2 1 3
// 1 3 1 2
// 1 4 2 1
// 2 4 3 2
// 3 4 2 2
// 5
// 1 4 3 3
// 4 2 2 3
// 1 3 2 2
// 2 3 2 2
// 1 3 4 4
// 样例输出：
// Yes
// Yes
// Yes
// No
// No

#include <bits/stdc++.h>
using namespace std;

const int N = 50005, M = 100005, B = 1000;  // B：一块放几条边

struct Edge {
    int u, v, a, b;
} e[M], ask[N];
int n, m, q;
int id[N];  // 第几个问，按 b 从小到大排
bool ans[N];

int f[N], sz[N];
int ma[N], mb[N];  // 这一堆里所有的边，a 最大是几，b 最大是几。一条边都没有，就是 -1
struct Step {
    int x, y, a, b;  // y 挂到了 x 下面，x 原来的 ma、mb
};
vector<Step> st;

int find(int x) {
    while (f[x] != x) x = f[x];
    return x;
}

// 两头本来就在一堆，ma、mb 也可能变大，所以也要记下来
void merge(const Edge& t) {
    int x = find(t.u), y = find(t.v);
    if (sz[x] < sz[y]) swap(x, y);
    st.push_back({x, y, ma[x], mb[x]});
    if (x != y) f[y] = x, sz[x] += sz[y];
    ma[x] = max({ma[x], ma[y], t.a});
    mb[x] = max({mb[x], mb[y], t.b});
}

void undo() {
    auto [x, y, a, b] = st.back();
    st.pop_back();
    if (x != y) f[y] = y, sz[x] -= sz[y];
    ma[x] = a, mb[x] = b;
}

bool byA(const Edge& s, const Edge& t) { return s.a < t.a; }
bool byB(const Edge& s, const Edge& t) { return s.b < t.b; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < m; i++) cin >> e[i].u >> e[i].v >> e[i].a >> e[i].b;
    cin >> q;
    for (int i = 0; i < q; i++) cin >> ask[i].u >> ask[i].v >> ask[i].a >> ask[i].b, id[i] = i;
    sort(e, e + m, byA);
    sort(id, id + q, [](int i, int j) { return ask[i].b < ask[j].b; });
    // 第 l 条到第 r - 1 条边是一块。前面的边，已经按 b 排好了
    for (int l = 0; l < m; l += B) {
        int r = min(m, l + B);
        int lo = e[l].a, hi = r < m ? e[r].a : INT_MAX;
        for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1, ma[i] = mb[i] = -1;
        st.clear();
        int j = 0;
        for (int k = 0; k < q; k++) {
            const Edge& t = ask[id[k]];
            if (t.a < lo || t.a >= hi) continue;  // a 不超过它的最后一条边，不在这一块里
            // 前面的边，a 全都够小，只用看 b。问的 b 越来越大，连上了就不用退
            for (; j < l && e[j].b <= t.b; j++) merge(e[j]);
            // 这一块的边，两个都要看，问完就退掉
            size_t old = st.size();
            for (int i = l; i < r; i++)
                if (e[i].a <= t.a && e[i].b <= t.b) merge(e[i]);
            int x = find(t.u);
            ans[id[k]] = x == find(t.v) && ma[x] == t.a && mb[x] == t.b;
            while (st.size() > old) undo();
        }
        sort(e + l, e + r, byB);
        inplace_merge(e, e + l, e + r, byB);
    }
    for (int i = 0; i < q; i++) cout << (ans[i] ? "Yes\n" : "No\n");
    return 0;
}
