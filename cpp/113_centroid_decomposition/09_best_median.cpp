// 一棵有 n 个点的树，每条边有一个数。所有 L 条边到 R 条边的路里，找一条中位数最大的。
// k 条边的路，中位数是把 k 个数从小到大排好（从第 0 个数起），第 k / 2 个，除不尽就舍掉小数。
// 对应原库：class184/Code05_Freezing1.java、class184/Code05_Freezing2.java
// 测试链接：https://www.luogu.com.cn/problem/CF150E
//
// 输入：第一行 n L R（n 最大 10 万）；后面 n - 1 行，每行 x y w，w 在 0 到 10^9 之间。至少有一条路满足要求
// 输出：这条路的两个头。有好几条的，哪一条都行
// 样例输入：
// 6 3 4
// 1 2 1
// 2 3 1
// 3 4 1
// 4 5 2
// 5 6 2
// 样例输出：
// 2 6

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, INF = 1e9;

int n, L, R;
int A, B, ans;     // 现在最好的一条路，两个头是谁，中位数是第几小的数
vector<int> nums;  // 所有边上的数，从小到大，去掉重复的。nums[0] 不用
int siz[N], fa[N], q[N];
int dep[N], up[N];  // 走了几条边，最后一条边上的数
bool del[N];
vector<pair<int, int>> g[N];

vector<vector<int>> part;  // c 的每一边，有哪些点，从上往下。矮的排在前面
int sum[N];                // 从 c 走过来，不小于 x 的边有几条，减去小于 x 的有几条
int best[N], who[N];       // 前面走过的点里，离 c 有 e 条边的，sum 最大是多少，是谁
int now[N], me[N];         // 现在这一边的，一样
int que[N];                // 单调队列，放的是几条边，best 从头到尾越来越小

int walk(int s, int p, int e, int w0) {
    int len = 0;
    q[len++] = s, fa[s] = p, dep[s] = e, up[s] = w0;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (auto [v, w] : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dep[v] = dep[u] + 1, up[v] = w;
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s) {
    int len = walk(s, 0, 0, 0);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

// 经过 c 的路里，有没有中位数不小于 x 的？也就是，不小于 x 的边，不比小于 x 的少
bool check(int c, int x) {
    int top = 0;  // 前面的，最多有几条边
    best[0] = 0, who[0] = c, sum[c] = 0;
    for (auto& a : part) {
        int d = dep[a.back()];
        fill(now + 1, now + d + 1, -INF);
        for (int u : a) {
            sum[u] = sum[fa[u]] + (up[u] >= x ? 1 : -1);
            if (sum[u] > now[dep[u]]) now[dep[u]] = sum[u], me[dep[u]] = u;
        }
        // 这一半有 i 条边，另一半要有 L - i 到 R - i 条。i 越来越小，这一段就一直往右挪
        int h = 0, t = 0;
        for (int i = d, j = 0; i >= 1; i--) {
            for (; j <= top && j <= R - i; j++) {
                while (h < t && best[que[t - 1]] <= best[j]) t--;
                que[t++] = j;
            }
            while (h < t && que[h] < L - i) h++;
            if (h < t && now[i] + best[que[h]] >= 0) {
                A = me[i], B = who[que[h]];
                return true;
            }
        }
        for (int i = 1; i <= d; i++)
            if (i > top || now[i] > best[i]) best[i] = now[i], who[i] = me[i];
        top = d;  // 矮的在前面，所以现在这一边不比前面的矮
    }
    return false;
}

void solve(int s) {
    int c = centroid(s);
    del[c] = true;
    part.clear();
    for (auto [v, w] : g[c]) {
        if (del[v]) continue;
        int len = walk(v, c, 1, w);
        part.push_back(vector<int>(q, q + len));
    }
    // 单调队列一开始，要把前面的从头放起，前面的最多 top 个。矮的先来，top 就不超过这一边的点数
    sort(part.begin(), part.end(), [](auto& a, auto& b) { return dep[a.back()] < dep[b.back()]; });
    int lo = ans, hi = nums.size() - 1;  // 不比现在的好，就不用找了，所以从 ans 开始
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (check(c, nums[mid])) lo = mid;
        else hi = mid - 1;
    }
    ans = lo;
    for (auto [v, w] : g[c])
        if (!del[v]) solve(v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> L >> R;
    nums.push_back(-1);
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back({y, w});
        g[y].push_back({x, w});
        nums.push_back(w);
    }
    sort(nums.begin(), nums.end());
    nums.erase(unique(nums.begin(), nums.end()), nums.end());
    solve(1);
    cout << A << " " << B << "\n";
    return 0;
}
