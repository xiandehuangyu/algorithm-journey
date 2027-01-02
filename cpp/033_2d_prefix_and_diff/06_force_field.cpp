// 每个力场是一个正方形，给出中心 (x, y) 和边长 side，边上也算被覆盖。求被最多的力场同时覆盖的点，被几个力场覆盖
// 对应原库：class048/Code05_StrongestForceField.java
// 测试链接：https://leetcode.cn/problems/xepqZ5/
//
// 输入：第一行 n；接下来 n 行，每行 x y side（1 <= n <= 100，0 <= x, y <= 1e9，1 <= side <= 1e9）
// 输出：最多的个数
// 样例输入：
// 4
// 4 4 6
// 7 5 3
// 1 6 2
// 5 6 3
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int fieldOfGreatestBlessing(vector<vector<int>>& f) {
    typedef long long ll;
    vector<ll> xs, ys;  // 所有的边所在的坐标
    for (auto& v : f) {
        // 左边界是 x - side / 2，side 是奇数时，会出现 .5。把所有坐标都乘 2，就全是整数了
        ll x = 2LL * v[0], y = 2LL * v[1], r = v[2];
        xs.push_back(x - r), xs.push_back(x + r);
        ys.push_back(y - r), ys.push_back(y + r);
    }
    // 离散化：排序、去重，之后用"排第几"代替真正的坐标。坐标有几十亿，但是不同的最多只有 2n 个
    for (auto* p : {&xs, &ys}) {
        sort(p->begin(), p->end());
        p->erase(unique(p->begin(), p->end()), p->end());
    }
    // 从 1 开始编号，这样做前缀和时，第 0 行、第 0 列都是 0
    auto id = [](vector<ll>& a, ll v) { return lower_bound(a.begin(), a.end(), v) - a.begin() + 1; };
    int n = xs.size(), m = ys.size();
    vector<vector<int>> d(n + 2, vector<int>(m + 2));
    for (auto& v : f) {
        ll x = 2LL * v[0], y = 2LL * v[1], r = v[2];
        int a = id(xs, x - r), c = id(xs, x + r), b = id(ys, y - r), e = id(ys, y + r);
        d[a][b]++, d[c + 1][e + 1]++;
        d[c + 1][b]--, d[a][e + 1]--;
    }
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            d[i][j] += d[i - 1][j] + d[i][j - 1] - d[i - 1][j - 1];
            ans = max(ans, d[i][j]);
        }
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> f(n, vector<int>(3));
    for (auto& v : f) cin >> v[0] >> v[1] >> v[2];
    cout << fieldOfGreatestBlessing(f) << "\n";
    return 0;
}
