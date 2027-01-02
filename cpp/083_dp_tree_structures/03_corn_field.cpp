// 一排玉米。每次选连着的一段，都长高 1，最多 k 次。然后拔掉一些，剩下的从左到右不能变矮。最多剩几株
// 对应原库：class131/Code03_CornField.java
// 测试链接：https://www.luogu.com.cn/problem/P3287
//
// 输入：第一行 n k；第二行 n 株玉米的高度。n 最大 1 万，k 最大 500，高度最大 5000
// 输出：最多剩几株
// 样例输入：
// 3 1
// 2 1 3
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int H = 5505, K = 505;
int n, k;
// 二维树状数组。两个下标：最后一株长高以后有多高；用了几次，加 1。里面存最多剩几株
int t[H][K];

void add(int x, int y, int v) {
    for (int i = x; i < H; i += i & -i)
        for (int j = y; j <= k + 1; j += j & -j) t[i][j] = max(t[i][j], v);
}

// 高度不超过 x，次数不超过 y - 1，最多剩几株
int query(int x, int y) {
    int v = 0;
    for (int i = x; i > 0; i -= i & -i)
        for (int j = y; j > 0; j -= j & -j) v = max(v, t[i][j]);
    return v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    while (n--) {
        int a;
        cin >> a;
        // 这一株长高 j 次。j 要从大到小：先放进去的，次数更多，后面的查不到，才不会把自己接在自己后面
        for (int j = k; j >= 0; j--) add(a + j, j + 1, query(a + j, j + 1) + 1);
    }
    cout << query(H - 1, k + 1) << "\n";
    return 0;
}
