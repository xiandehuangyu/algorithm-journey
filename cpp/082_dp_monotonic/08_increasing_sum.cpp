// 选连续的一段，每个数可以变小，也可以不变，要变成从左到右越来越大，不能一样。变完以后，加起来最大是多少
// 对应原库：class130/Code07_MaximumOrderSum.java（原库没有测试链接。和力扣 2355 一样，那一题要会员）
//
// 输入：第一行 n；第二行 n 个正整数。n 和每个数，最大 100 万
// 输出：最大是多少
// 样例输入：
// 3
// 5 4 9
// 样例输出：
// 16

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;
int n, a[N], st[N];  // st 是单调栈，存第几个数。从底到顶，a[i] - i 越来越大，也可以一样
long long f[N];      // f[i]：最后一个是第 i 个，加起来最大是多少

// x + (x - 1) + (x - 2) + …… 一共 c 个，减到 0 就停
long long down(long long x, long long c) {
    c = min(c, x);
    return (x + x - c + 1) * c / 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    long long ans = 0;
    int t = 0;  // 栈顶是 st[t]。st[0] 是 0，左边没有了，就停在这里
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        // 从 i 往左，每次减 1：a[i], a[i] - 1, a[i] - 2 ……
        // 减到第 j 个的时候，是 a[i] - (i - j)。第一次不小于 a[j]，第 j 个就不用变了，从它往左，就是 f[j]
        // a[i] - (i - j) >= a[j]，就是 a[j] - j <= a[i] - i。左边最近的一个，用单调栈找
        while (t > 0 && a[st[t]] - st[t] > a[i] - i) t--;
        int j = st[t];
        f[i] = down(a[i], i - j) + f[j];
        ans = max(ans, f[i]);
        st[++t] = i;
    }
    cout << ans << "\n";
    return 0;
}
