// n 个数，都不一样。对每个数，在它的右边，找最近的和第二近的。差得越少越近，差得一样多，小的那个更近
// 对应原库：class129/Code04_FindNear.java（原库没有测试链接）
//
// 输入：第一行 n；第二行 n 个数
// 输出：n 行，每行四个数：最近的是第几个，差多少；第二近的是第几个，差多少。没有就都是 0
// 样例输入：
// 4
// 3 5 7 1
// 样例输出：
// 4 2 2 2
// 3 2 4 4
// 4 6 0 0
// 0 0 0 0

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, h[N];
int lft[N], rgt[N];  // 从小到大排成一队，i 的前一个是谁，后一个是谁。0 是没有
int to1[N], to2[N];  // 最近的是第几个，第二近的是第几个。0 是没有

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> h[i];
    nearest();
    for (int i = 1; i <= n; i++) {
        cout << to1[i] << " " << (to1[i] ? dist(i, to1[i]) : 0) << " ";
        cout << to2[i] << " " << (to2[i] ? dist(i, to2[i]) : 0) << "\n";
    }
    return 0;
}
