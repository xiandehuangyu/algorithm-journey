// 两个字符串的最长公共子序列。a 很长，有 100 万；b 很短，只有 1000。都是小写字母
// 对应原库：class128/Code03_AddLimitLcs.java（原库没有测试链接）
//
// 输入：两行，a 和 b
// 输出：最长多长
// 样例输入：
// abcbdab
// bdcaba
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005, M = 1005;
int nxt[N][26];  // nxt[i][c]：a 的第 i 个字符后面，最近的字母 c 是第几个。没有就是 n + 1
int f[M];        // f[j]：选出长 j 的公共子序列，最少用到 a 的前几个字符。选不出来是 n + 1

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string a, b;
    cin >> a >> b;
    int n = a.size(), m = b.size();
    fill(nxt[n + 1], nxt[n + 1] + 26, n + 1);
    fill(nxt[n], nxt[n] + 26, n + 1);
    for (int i = n - 1; i >= 0; i--) {
        copy(nxt[i + 1], nxt[i + 1] + 26, nxt[i]);
        nxt[i][a[i] - 'a'] = i + 1;  // a[i] 是第 i + 1 个字符，就在第 i 个的后面
    }
    fill(f + 1, f + m + 1, n + 1);  // f[0] = 0：什么都不选，一个都不用
    for (int i = 0; i < m; i++)
        for (int j = i + 1; j >= 1; j--)                  // 从大到小，f[j - 1] 就还没有用过 b[i]
            f[j] = min(f[j], nxt[f[j - 1]][b[i] - 'a']);  // 不选 b[i]，或者选它当第 j 个
    int ans = m;
    while (f[ans] > n) ans--;
    cout << ans << "\n";
    return 0;
}
