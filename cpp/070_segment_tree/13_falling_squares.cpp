// 方块一个一个从高处掉下来，碰到别的方块的顶，或者碰到地面，就停住，不再动。每掉一个，问现在最高有多高。只擦到边不算碰到
// 对应原库：class111/Code01_FallingSquares.java
// 测试链接：https://leetcode.cn/problems/falling-squares/
//
// 输入：第一行 n（最大 1000）；下面 n 行，每行两个数：方块的左边在哪里（最大 10^8），边长（最大 10^6）
// 输出：一行 n 个数，每掉一个以后，最高有多高
// 样例输入：
// 4
// 1 2
// 2 3
// 6 1
// 5 2
// 样例输出：
// 2 5 5 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> mx, to;  // 这一段最高有多高；欠孩子的：高度都改成 to。高度都大于 0，所以 0 就表示没有欠

void lazy(int i, int v) {
    mx[i] = to[i] = v;
}

void down(int i) {
    if (to[i] == 0) return;
    lazy(i << 1, to[i]);
    lazy(i << 1 | 1, to[i]);
    to[i] = 0;
}

void change(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) {
        lazy(i, v);
        return;
    }
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) change(i << 1, l, mid, x, y, v);
    if (y > mid) change(i << 1 | 1, mid + 1, r, x, y, v);
    mx[i] = max(mx[i << 1], mx[i << 1 | 1]);
}

int query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return mx[i];
    int mid = (l + r) >> 1, ans = 0;
    down(i);
    if (x <= mid) ans = max(ans, query(i << 1, l, mid, x, y));
    if (y > mid) ans = max(ans, query(i << 1 | 1, mid + 1, r, x, y));
    return ans;
}

vector<int> fallingSquares(vector<vector<int>>& a) {
    // 离散化：只有这些位置会用到。左边在 1，边长 2，占的是第 1、2 格，右头是 1 + 2 - 1。
    // 减 1 以后，两个方块只是挨着，占的格子就不会重复，正好是"擦到不算"
    vector<int> xs;
    for (auto& p : a) {
        xs.push_back(p[0]);
        xs.push_back(p[0] + p[1] - 1);
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int m = xs.size(), high = 0;
    mx.assign(m * 4, 0);
    to.assign(m * 4, 0);
    auto id = [&](int x) { return lower_bound(xs.begin(), xs.end(), x) - xs.begin() + 1; };
    vector<int> ans;
    for (auto& p : a) {
        int x = id(p[0]), y = id(p[0] + p[1] - 1);
        int h = query(1, 1, m, x, y) + p[1];  // 落在这一段最高的地方，再加上自己的边长
        change(1, 1, m, x, y, h);             // 从上面看，这一段现在都是 h
        high = max(high, h);
        ans.push_back(high);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    vector<vector<int>> a(n, vector<int>(2));
    for (auto& p : a) cin >> p[0] >> p[1];
    for (int h : fallingSquares(a)) cout << h << " ";
    cout << "\n";
    return 0;
}
