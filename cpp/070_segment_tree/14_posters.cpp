// 一面墙，从左到右是第 1 格到第 n 格。按顺序贴 m 张海报，第 i 张贴在第 x 格到第 y 格，后贴的盖住先贴的。最后能看见几张？露出一点也算
// 对应原库：class111/Code05_Posters1.java、class111/Code05_Posters2.java
// 测试链接：https://www.luogu.com.cn/problem/P3740
//
// 输入：第一行 n（最大 10^7）和 m（最大 1000）；下面 m 行，每行 x 和 y（最大 10^7，可能超出墙）
// 输出：最后能看见几张
// 样例输入：
// 10 3
// 1 10
// 1 4
// 6 10
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int M = 1005;
int n, m, a[M], b[M];
int c[M << 4];  // 这一段贴的全是第 c 张。0 表示没有贴，或者不是同一张。最多有 4000 个位置，再开 4 倍
bool seen[M];

void down(int i) {
    if (c[i] == 0) return;
    c[i << 1] = c[i << 1 | 1] = c[i];
    c[i] = 0;  // 马上要在里面贴别的了，不再是同一张
}

void paste(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) {
        c[i] = v;
        return;
    }
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) paste(i << 1, l, mid, x, y, v);
    if (y > mid) paste(i << 1 | 1, mid + 1, r, x, y, v);
}

// 全部贴完以后走一遍，看到一张就记下来
void look(int i, int l, int r) {
    if (c[i]) {
        seen[c[i]] = true;  // 整段都是这一张，下面不用看了。下面可能还有旧的，已经被盖住了
        return;
    }
    if (l == r) return;
    int mid = (l + r) >> 1;
    look(i << 1, l, mid);
    look(i << 1 | 1, mid + 1, r);
}

int main() {
    cin >> n >> m;
    vector<int> xs;
    for (int i = 1; i <= m; i++) {
        cin >> a[i] >> b[i];
        b[i] = min(b[i], n);  // 墙外面的看不见
        if (a[i] <= b[i]) {
            xs.push_back(a[i]);
            xs.push_back(b[i]);
        }
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    // 4 和 6 中间还有一个 5，离散化以后变成挨着的，5 就不见了。所以隔开的两个中间，都要补一个
    int k = xs.size();
    for (int i = 1; i < k; i++)
        if (xs[i] - xs[i - 1] > 1) xs.push_back(xs[i - 1] + 1);
    sort(xs.begin(), xs.end());
    k = xs.size();
    auto id = [&](int x) { return lower_bound(xs.begin(), xs.end(), x) - xs.begin() + 1; };
    for (int i = 1; i <= m; i++)
        if (a[i] <= b[i]) paste(1, 1, k, id(a[i]), id(b[i]), i);
    if (k > 0) look(1, 1, k);
    cout << count(seen + 1, seen + m + 1, true) << "\n";
    return 0;
}
