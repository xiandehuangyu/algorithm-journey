// n 个数。站在第 p 个位置，每次往后跳 a[p] + k 格，跳几次才会超过 n？问 q 次，每次的 p 和 k 都不一样
// 对应原库：class175/Code02_ArrayQueries1.java、class175/Code02_ArrayQueries2.java
// 测试链接：https://www.luogu.com.cn/problem/CF797E
//
// 输入：第一行 n（最大 10^5）；第二行 n 个数（1 到 n）；第三行 q（最大 10^5）；后面 q 行，每行 p、k（1 到 n）
// 输出：每问一行，跳几次
// 样例输入：
// 3
// 1 1 1
// 3
// 1 1
// 2 1
// 3 1
// 样例输出：
// 2
// 1
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, B = 300;

int n, q;
int a[N], ans[N];
int f[N * 3];                   // f[p]：k 定好以后，从 p 开始，跳几次超过 n。超过 n 的位置，都是 0 次
vector<pair<int, int>> que[N];  // que[k]：k 一样的问，放在一起，{从哪里开始, 第几个问}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    cin >> q;
    for (int i = 0; i < q; i++) {
        int p, k;
        cin >> p >> k;
        que[k].push_back({p, i});
    }
    for (int k = 1; k <= n; k++) {
        if (que[k].empty()) continue;
        if (k < B) {  // 从后往前，一次把每个位置都算好。f 只管这一个 k，换一个 k 就重新算，不用全都留着
            for (int p = n; p >= 1; p--) f[p] = f[p + a[p] + k] + 1;
            for (auto [p, i] : que[k]) ans[i] = f[p];
        } else {  // 一次至少跳 B 格，没几步就跳出去了
            for (auto [p, i] : que[k])
                while (p <= n) p += a[p] + k, ans[i]++;
        }
    }
    for (int i = 0; i < q; i++) cout << ans[i] << "\n";
    return 0;
}
