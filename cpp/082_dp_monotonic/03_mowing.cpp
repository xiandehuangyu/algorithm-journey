// 一排 n 头牛，选一些出来干活，不能选连着的超过 k 头。选出来的，能力加起来最大是多少
// 对应原库：class130/Code03_ChooseLimitMaximumSum.java
// 测试链接：https://www.luogu.com.cn/problem/P2627
//
// 输入：第一行 n k；接着 n 行，每头牛的能力。n 最大 10 万，能力最大 10 亿
// 输出：最大是多少
// 样例输入：
// 5 2
// 1
// 2
// 3
// 4
// 5
// 样例输出：
// 12

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, k;
long long s[N];  // 前缀和
long long f[N];  // f[i]：不选第 i 头，前 i 头里最多选到多少
int q[N];        // 单调队列，存上一头不选的是谁。从头到尾，val 越来越小

// f[i] = f[j] + (s[i - 1] - s[j])。和 j 有关的放在一起，就是它
long long val(int j) { return f[j] - s[j]; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> s[i], s[i] += s[i - 1];
    int h = 0, t = 0;
    // 最前面和最后面，各多加一头不选的牛：第 0 头，第 n + 1 头
    for (int i = 1; i <= n + 1; i++) {
        // 上一头不选的是 j，中间 j + 1 到 i - 1 都选，最多 k 头，所以 j 从 i - k - 1 到 i - 1
        while (h < t && val(q[t - 1]) <= val(i - 1)) t--;
        q[t++] = i - 1;
        if (q[h] < i - k - 1) h++;
        f[i] = val(q[h]) + s[i - 1];
    }
    cout << f[n + 1] << "\n";
    return 0;
}
