// 一排贝壳，每个有一种颜色。很多次询问：第 l 个到第 r 个，一共有几种不同的颜色？
// 对应原库：class109/Code04_DifferentColors.java
// 测试链接：https://www.luogu.com.cn/problem/P1972
//
// 输入：第一行 n；第二行 n 个颜色；第三行 m；下面 m 行，每行 l 和 r。n、m、颜色最大都是 10^6
// 输出：每次询问，输出一行
// 样例输入：
// 6
// 1 2 1 3 2 1
// 3
// 1 3
// 2 5
// 3 6
// 样例输出：
// 2
// 3
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;
int n, m;
int a[N], t[N], last[N];  // last[c]：颜色 c 最靠右的位置
int L[N], ans[N];
int head[N], nxt[N];  // 按右边界分组：head[r] 是右边界等于 r 的最后一个询问，nxt 是它的前一个

void add(int i, int v) {
    for (; i <= n; i += i & -i) t[i] += v;
}

int sum(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += t[i];
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    cin >> m;
    for (int i = 1; i <= m; i++) {
        int r;
        cin >> L[i] >> r;
        nxt[i] = head[r];
        head[r] = i;
    }
    // 先不回答，把询问全部读进来，按右边界从左到右回答
    for (int r = 1; r <= n; r++) {
        int c = a[r];
        // 每种颜色，只留下最靠右的一个。因为左边界不管在哪里，最靠右的这个，总是最先被包进来的
        if (last[c]) add(last[c], -1);
        add(r, 1);
        last[c] = r;
        for (int i = head[r]; i; i = nxt[i]) ans[i] = sum(r) - sum(L[i] - 1);
    }
    for (int i = 1; i <= m; i++) cout << ans[i] << "\n";
    return 0;
}
