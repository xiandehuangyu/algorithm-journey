// n 滴水，第 i 滴在 (x, y)，每秒往下落 1。在 x 轴上放一个花盆，边沿也算接住。
// 要让接到的第一滴和最后一滴，时间至少相差 d，花盆最窄是多少
// 对应原库：class054/Code03_FallingWaterSmallestFlowerPot.java
// 测试链接：https://www.luogu.com.cn/problem/P2698
//
// 输入：第一行 n d；接下来 n 行，每行 x y（1 <= n <= 1e5，1 <= d <= 1e6，0 <= x, y <= 1e6）
// 输出：最窄的宽度，做不到输出 -1
// 样例输入：
// 4 5
// 6 3
// 2 4
// 4 10
// 12 15
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
pair<int, int> p[N];  // {x, y}
int mx[N], mn[N];     // 两个单调队列，维护窗口里 y 的最大值、最小值

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, d;
    cin >> n >> d;
    for (int i = 0; i < n; i++) cin >> p[i].first >> p[i].second;
    // 按 x 排序之后，花盆接到的水滴，就是连续的一段。花盆的左右两边，没有必要超出两头的水滴
    sort(p, p + n);
    int h1 = 0, t1 = 0, h2 = 0, t2 = 0, ans = INT_MAX;
    for (int l = 0, r = 0; r < n; r++) {
        int y = p[r].second;
        while (h1 < t1 && p[mx[t1 - 1]].second <= y) t1--;
        mx[t1++] = r;
        while (h2 < t2 && p[mn[t2 - 1]].second >= y) t2--;
        mn[t2++] = r;
        // 求最短：只要合格就更新答案，然后左边出去一个，继续看还合不合格。
        // d >= 1，窗口里只剩一滴水时，差是 0，一定不合格，所以 l 不会超过 r，队列也不会空
        while (p[mx[h1]].second - p[mn[h2]].second >= d) {
            ans = min(ans, p[r].first - p[l].first);
            if (mx[h1] == l) h1++;
            if (mn[h2] == l) h2++;
            l++;
        }
    }
    cout << (ans == INT_MAX ? -1 : ans) << "\n";
    return 0;
}
