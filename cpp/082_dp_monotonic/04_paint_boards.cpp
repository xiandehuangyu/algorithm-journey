// n 块木板排成一排，m 个工人。每个工人只能刷连着的一段，最多 l 块，而且必须有第 s 块，每刷一块得 p 块钱。也可以不刷
// 每块木板最多刷一次。所有工人一共最多得多少钱
// 对应原库：class130/Code04_PaintingMaximumScore.java
// 测试链接：https://www.luogu.com.cn/problem/P10978
// 测试链接：https://ac.nowcoder.com/acm/contest/1049/A
//
// 输入：第一行 n m；接着 m 行，每行 l p s。n 最大 16000，m 最大 100，p 最大 10000，s 都不一样
//       可能有好几组，所以读到文件结束
// 输出：每组一行，最多得多少钱
// 样例输入：
// 8 4
// 3 2 2
// 3 2 3
// 3 3 5
// 1 1 7
// 样例输出：
// 17

#include <bits/stdc++.h>
using namespace std;

const int N = 16005;
struct Worker {
    int l, p, s;
    bool operator<(const Worker& o) const { return s < o.s; }
} w[105];
int n, m;
int f[N], g[N];  // f[j]：前面的工人，刷前 j 块，最多得多少钱。g 是加上这个工人以后
int q[N];        // 单调队列，存前面的工人刷到第几块。从头到尾，val 越来越小

// 这个工人刷第 k + 1 到第 j 块，得 f[k] + p * (j - k)。和 k 有关的放在一起，就是它
int val(int k, int p) { return f[k] - p * k; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n >> m) {
        for (int i = 0; i < m; i++) cin >> w[i].l >> w[i].p >> w[i].s;
        sort(w, w + m);  // 必须刷的那一块在左边的，先安排
        fill(f, f + n + 1, 0);
        for (int i = 0; i < m; i++) {
            int l = w[i].l, p = w[i].p, s = w[i].s, h = 0, t = 0;
            // 这个工人必须刷第 s 块，所以前面的工人，最多刷到第 s - 1 块
            for (int k = max(0, s - l); k < s; k++) {
                while (h < t && val(q[t - 1], p) <= val(k, p)) t--;
                q[t++] = k;
            }
            for (int j = 1; j <= n; j++) {
                g[j] = max(f[j], g[j - 1]);  // 这个工人不刷，或者第 j 块不刷
                if (j < s) continue;
                if (h < t && q[h] < j - l) h++;  // 最多刷 l 块。j 往右一格，左边可能少一个
                if (h < t) g[j] = max(g[j], val(q[h], p) + p * j);
            }
            copy(g, g + n + 1, f);
        }
        cout << f[n] << "\n";
    }
    return 0;
}
