// n 个城市从西到东，两个城市的距离是海拔差多少。A 和 B 轮流开车，A 先开，一直往东
// A 每次去第二近的城市，B 每次去最近的城市。去不了，或者一共会超过 x，就停下来
// 对应原库：class129/Code05_RoadTrip.java
// 测试链接：https://www.luogu.com.cn/problem/P1081
//
// 输入：第一行 n；第二行 n 个海拔，都不一样；第三行 x0；第四行 m；接着 m 行，每行 s x
// 输出：第一行，走 x0 的时候，从哪里出发，A 开的路 ÷ B 开的路 最小，一样小就选海拔高的，B 开了 0 当作无穷大
//       接着 m 行，从 s 出发，最多走 x，A 和 B 各开了多少
// 样例输入：
// 4
// 2 3 1 4
// 3
// 4
// 1 3
// 2 3
// 3 3
// 4 3
// 样例输出：
// 1
// 1 1
// 2 0
// 0 0
// 0 0

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, P = 17;
int n, h[N];
int lft[N], rgt[N];  // 从低到高排成一队，i 的前一个是谁，后一个是谁。0 是没有
int to1[N], to2[N];  // 最近的城市，第二近的城市。0 是没有
// 一轮是 A 开一次，B 再开一次。从 i 出发，走 2^p 轮：
int to[P][N];                  // 到哪里。走不完是 0
long long da[P][N], db[P][N];  // A 开了多少，B 开了多少

long long dist(int i, int j) { return abs(h[i] - h[j]); }  // 最大 20 亿，int 放得下，两段加起来就放不下了

// 对 i 来说，x 是不是比 y 更近。y 是 0，就是还没有
bool closer(int i, int x, int y) {
    if (!y) return true;
    long long p = dist(i, x), q = dist(i, y);
    return p != q ? p < q : h[x] < h[y];
}

void nearest() {
    vector<int> id(n);
    iota(id.begin(), id.end(), 1);
    sort(id.begin(), id.end(), [](int x, int y) { return h[x] < h[y]; });
    for (int i = 0; i + 1 < n; i++) rgt[id[i]] = id[i + 1], lft[id[i + 1]] = id[i];
    // 从左往右，做完一个，就让它离开队伍。所以轮到 i 的时候，队伍里只有 i 和它右边的
    for (int i = 1; i <= n; i++) {
        int l = lft[i], r = rgt[i];
        for (int j : {l, lft[l], r, rgt[r]}) {  // 只看队伍里，它前面的两个、后面的两个
            if (!j) continue;
            if (closer(i, j, to1[i])) to2[i] = to1[i], to1[i] = j;  // 原来最近的，变成第二近的
            else if (closer(i, j, to2[i])) to2[i] = j;
        }
        if (l) rgt[l] = r;  // i 离开，它前面的和后面的接上
        if (r) lft[r] = l;
    }
}

// 从 s 出发，最多走 x，A 和 B 各开了多少
pair<long long, long long> travel(int s, long long x) {
    long long a = 0, b = 0;
    for (int p = P - 1; p >= 0; p--)
        if (to[p][s] && a + b + da[p][s] + db[p][s] <= x) {
            a += da[p][s], b += db[p][s];
            s = to[p][s];
        }
    // 剩下的不够一轮了，但是 A 可能还能自己再开一次
    if (to2[s] && a + b + dist(s, to2[s]) <= x) a += dist(s, to2[s]);
    return {a, b};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> h[i];
    nearest();
    for (int i = 1; i <= n; i++) {
        int k = to2[i];               // A 开到 k，B 再从 k 开到 to1[k]
        if (!k || !to1[k]) continue;  // 有一个人开不了，就走不完一轮，to 是 0
        to[0][i] = to1[k];
        da[0][i] = dist(i, k), db[0][i] = dist(k, to1[k]);
    }
    for (int p = 1; p < P; p++)
        for (int i = 1; i <= n; i++) {
            int k = to[p - 1][i];  // 先走一半的轮数到 k，再走一半。走不完的 k 是 0，0 号的 to 也是 0
            to[p][i] = to[p - 1][k];
            da[p][i] = da[p - 1][i] + da[p - 1][k];
            db[p][i] = db[p - 1][i] + db[p - 1][k];
        }
    long long x0;
    cin >> x0;
    int best = 0;
    long long ba = 1, bb = 0;  // 现在最小的是 ba / bb。1 / 0 当作无穷大
    for (int i = 1; i <= n; i++) {
        auto [a, b] = travel(i, x0);
        if (b == 0) a = 1;
        // a / b 和 ba / bb 比大小，交叉着乘，就不用除法。都不超过 10 亿，乘起来放得下
        if (!best || a * bb < ba * b || (a * bb == ba * b && h[i] > h[best])) best = i, ba = a, bb = b;
    }
    cout << best << "\n";
    int m;
    cin >> m;
    while (m--) {
        int s;
        long long x;
        cin >> s >> x;
        auto [a, b] = travel(s, x);
        cout << a << " " << b << "\n";
    }
    return 0;
}
