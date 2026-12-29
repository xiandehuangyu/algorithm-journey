// 一条街上有 n 个商店，每个商店有一件东西一直都在卖，知道价钱。然后按先后有 m 件事，有两种：
// 0 s v：新的一天，第 s 个商店进了一件新的，价钱是 v
// 1 l r x d：今天有人来买，只逛第 l 个到第 r 个商店，只看最近 d 天进的（今天也算），还有一直在卖的那些
//            挑一件，让价钱异或 x 最大，最大是多少？
// 只有进货会让日子过一天。第一次进货之前，还没有新的
// 对应原库：class167/Code06_MarsStore1.java、class167/Code06_MarsStore2.java
// 测试链接：https://www.luogu.com.cn/problem/P4585
//
// 输入：第一行 n、m；第二行 n 个价钱；下面 m 行，每行一件事。所有的数都在 0 到 10 万之间
// 输出：每次有人来买，打印一行
// 样例输入：
// 4 6
// 1 2 3 4
// 1 1 4 1 0
// 0 1 4
// 0 1 3
// 1 1 1 1 0
// 1 1 1 1 1
// 1 1 2 1 2
// 样例输出：
// 5
// 0
// 2
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, B = 17, T = N * (B + 1);  // 10 万比 2^17 小，所以一个数是 17 位

struct Item {
    int s, v, day;  // 哪个商店，价钱，第几天进的。一直在卖的，当成第 0 天进的
} a[N * 2];
struct Buy {
    int l, r, x, from, to, ans;  // 逛哪几个商店；看第 from 天到第 to 天进的
} c[N];
int n, m, k, days, cnt;  // 一共 k 件东西，cnt 个人来买
int first[N];            // 东西按商店排好以后，第 s 个商店的，从第几件开始

vector<int> g[N << 2];  // g[i]：挂在第 i 格上的，是第几个来买的
vector<int> h[N << 2];  // h[i]：第 i 格管的那几天里，进的是哪几件

int root[N], tr[T][2], num[T], tot;  // 可持久化前缀树

// 旧的头是 i。多放一个数 x，返回新的头
int insert(int i, int x) {
    int head = ++tot, j = head;
    num[j] = num[i] + 1;
    for (int b = B - 1; b >= 0; b--) {
        int z = x >> b & 1;
        tr[j][z ^ 1] = tr[i][z ^ 1];
        tr[j][z] = ++tot;
        i = tr[i][z], j = tr[j][z];
        num[j] = num[i] + 1;
    }
    return head;
}

// 第 v 棵比第 u 棵多出来的数里，挑一个和 x 异或，最大是多少。一个数都没有，就是 0
int best(int u, int v, int x) {
    int s = 0;
    for (int b = B - 1; b >= 0; b--) {
        int z = (x >> b & 1) ^ 1;
        if (num[tr[v][z]] > num[tr[u][z]]) s |= 1 << b;
        else z ^= 1;
        u = tr[u][z], v = tr[v][z];
    }
    return s;
}

// 第 id 个来买的，能买第 x 天到第 y 天进的
void add(int i, int l, int r, int x, int y, int id) {
    if (x > y) return;
    if (x <= l && r <= y) {
        g[i].push_back(id);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) add(i << 1, l, mid, x, y, id);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, id);
}

// 第 id 件是第 x 天进的。从最上面走到第 x 天，路过的每一格都管着这一天，都放一份
void put(int i, int l, int r, int x, int id) {
    h[i].push_back(id);
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (x <= mid) put(i << 1, l, mid, x, id);
    else put(i << 1 | 1, mid + 1, r, x, id);
}

// 第 i 格：这几天进的，挂在这里的人全都能买，只要再看是哪几个商店
void solve(int i) {
    tot = 0;  // 每一格都重新种一棵，用完就不要了
    for (int j = 1; j <= (int)h[i].size(); j++) root[j] = insert(root[j - 1], a[h[i][j - 1]].v);
    for (int id : g[i]) {
        // h[i] 是按商店从小到大放的。第 l 个商店前面有 u 件，到第 r 个商店为止有 v 件
        int u = lower_bound(h[i].begin(), h[i].end(), first[c[id].l]) - h[i].begin();
        int v = lower_bound(h[i].begin(), h[i].end(), first[c[id].r + 1]) - h[i].begin();
        c[id].ans = max(c[id].ans, best(root[u], root[v], c[id].x));
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        k++;
        a[k].s = i;
        cin >> a[k].v;
    }
    while (m--) {
        int op, d;
        cin >> op;
        if (op == 0) {
            k++;
            cin >> a[k].s >> a[k].v;
            a[k].day = ++days;
        } else {
            Buy& t = c[++cnt];
            cin >> t.l >> t.r >> t.x >> d;
            t.from = max(1, days - d + 1), t.to = days;
        }
    }
    sort(a + 1, a + k + 1, [](const Item& p, const Item& q) { return p.s < q.s; });
    for (int s = 1, i = 1; s <= n + 1; s++) {
        while (i <= k && a[i].s < s) i++;
        first[s] = i;
    }
    for (int i = 1; i <= k; i++) put(1, 0, days, a[i].day, i);  // 按商店的先后放，每一格里就都是排好的
    for (int i = 1; i <= cnt; i++) {
        add(1, 0, days, 0, 0, i);  // 一直在卖的
        add(1, 0, days, c[i].from, c[i].to, i);
    }
    // 每一格只看自己这里的，谁先谁后都一样，也没有要退的
    for (int i = 1; i < (days + 1) * 4; i++)
        if (!g[i].empty()) solve(i);
    for (int i = 1; i <= cnt; i++) cout << c[i].ans << "\n";
    return 0;
}
