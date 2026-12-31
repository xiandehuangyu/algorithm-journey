// n 个数，切成一段一段的，每一段里，最多只能有 k 种数。最少要切成几段？k 是 1、2……n 的时候，都要回答
// 对应原库：class175/Code06_TillCollapse1.java、class175/Code06_TillCollapse2.java
// 测试链接：https://www.luogu.com.cn/problem/CF786C
//
// 输入：第一行 n（最大 10^5）；第二行 n 个数（1 到 n）
// 输出：n 个数，第 k 个是每段最多 k 种的时候，最少切成几段
// 样例输入：
// 5
// 1 3 4 3 3
// 样例输出：
// 4 2 1 1 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, id;
int a[N], ans[N];
int seen[N];  // seen[v]：v 上一次出现，是在编号是几的那一段里

// 每段最多 k 种，最少切成几段：能放就放，放不下了，再新开一段
int cut(int k) {
    int res = 1, kind = 0;
    id++;  // 每一段的编号都不一样，这样 seen 就不用清空
    for (int i = 1; i <= n; i++) {
        if (seen[a[i]] == id) continue;         // 这一段里已经有了，不多一种
        if (++kind > k) res++, id++, kind = 1;  // 多出来一种，放不下了，从它开始，新开一段
        seen[a[i]] = id;
    }
    return res;
}

// ans[l] 和 ans[r] 已经算好了，把中间的都填上
void solve(int l, int r) {
    if (r - l < 2) return;
    if (ans[l] == ans[r]) {  // k 越大，段数只会越少。两头一样，中间的就全都一样，不用算了
        fill(ans + l + 1, ans + r, ans[l]);
        return;
    }
    int mid = (l + r) / 2;
    ans[mid] = cut(mid);
    solve(l, mid);
    solve(mid, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    ans[1] = cut(1);
    ans[n] = cut(n);
    solve(1, n);
    for (int k = 1; k <= n; k++) cout << ans[k] << " \n"[k == n];
    return 0;
}
