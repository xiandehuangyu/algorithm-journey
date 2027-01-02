// 一段数里最大的数，如果有好几个，就看最左边的那个，它的位置叫"最大值位置"
// 给一个长度 n 的数组 a。数一数有多少个数组 b：
// 长度也是 n，每个数都在 1～m，而且不管选哪一段，a 和 b 的最大值位置都一样
// 对应原库：class151/Code04_CountingProblem.java
// 测试链接：https://www.luogu.com.cn/problem/CF1748E
//
// 输入：第一行 t，有几组。每组第一行 n m，第二行 n 个数（所有组的 n × m 加起来，最大 10^6）
// 输出：每组一行，有多少个 b，对 10^9 + 7 取余
// 样例输入：
// 4
// 3 3
// 1 3 2
// 4 2
// 2 2 2 2
// 6 9
// 6 9 6 9 6 9
// 9 100
// 10 40 20 20 100 60 80 60 60
// 样例输出：
// 8
// 5
// 11880
// 351025663

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
const int MOD = 1000000007;

int a[N], ls[N], rs[N];
int st[N], top;
int n, m;
vector<int> dp;  // 第 i 行第 j 格：以 i 为头的这棵树，每个数都不超过 j，有几种填法

int& f(int i, int j) { return dp[i * (m + 1) + j]; }  // n × m 才有限，所以每组按大小现开，排成一长条

// i 的左右两边都填好了，算 i 这一行
void calc(int i) {
    int l = ls[i], r = rs[i];
    f(i, 0) = 0;
    for (int j = 1; j <= m; j++) {
        // 头不到 j：就是 f(i, j - 1)。头正好是 j：左边都要比 j 小，右边可以等于 j
        f(i, j) = (f(i, j - 1) + (long long)f(l, j - 1) * f(r, j)) % MOD;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) cin >> a[i];
        dp.assign((n + 1) * (m + 1), 0);
        for (int j = 0; j <= m; j++) f(0, j) = 1;  // 空的，只有一种：什么都不填
        for (int i = 1; i <= n; i++) {
            int last = 0;
            // 一样大的不弹：左边的当头，后来的到它的右边去
            while (top && a[st[top]] < a[i]) {
                last = st[top--];
                calc(last);  // 弹出来以后，它的左右孩子不会再变了，正好算它
            }
            ls[i] = last;
            rs[i] = 0;
            if (top) rs[st[top]] = i;
            st[++top] = i;
        }
        while (top) calc(st[top--]);  // 剩下的，从下往上算
        cout << f(st[1], m) << "\n";  // 最后弹出来的就是头
    }
    return 0;
}
