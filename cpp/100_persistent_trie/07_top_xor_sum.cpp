// 有 n 个数，随便选两个异或，一共有 n × (n - 1) / 2 个结果。最大的 k 个加起来是多少？打印除以 10^9 + 7 的余数
// 对应原库：class159/Code07_Friends1.java、class159/Code07_Friends2.java
// 测试链接：https://www.luogu.com.cn/problem/CF241B
//
// 输入：第一行 n（最大 50000）、k（0 到 n × (n - 1) / 2）；第二行 n 个数，每个数在 0 到 10^9 之间
// 输出：一个数
// 样例输入：
// 3 2
// 1 2 3
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 50005, B = 30, T = N * B;

int a[N];
int bit[N][B];              // bit[i][b]：前 i 个数里，第 b 位是 1 的有几个
int tr[T][2], cnt[T], tot;  // 只有一棵，就是普通的前缀树
int from[T];                // 走过这里的数，是第 from[i] 个到第 from[i] + cnt[i] - 1 个
int at[N];                  // 第 i 个数走到了哪里

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll k;
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> a[i];
    sort(a + 1, a + n + 1);  // 从小到大排好，前几位一样的就挨在一起，所以每个点管着连续的一段
    tot = 1;
    for (int i = 1; i <= n; i++) {
        for (int b = 0; b < B; b++) bit[i][b] = bit[i - 1][b] + (a[i] >> b & 1);
        int j = 1;
        for (int b = B - 1; b >= 0; b--) {
            int c = a[i] >> b & 1;
            if (!tr[j][c]) tr[j][c] = ++tot, from[tot] = i;
            j = tr[j][c];
            cnt[j]++;
        }
        at[i] = 1;
    }
    k *= 2;      // 当成 n 行 n 列的表。每一对都出现两次，所以找前 2k 大。自己异或自己是 0，不影响
    ll sum = 0;  // 最多 2.5 × 10^9 个，每个不到 2^30，加起来不到 2.7 × 10^18，long long 放得下
    int kth = 0;
    for (int b = B - 1; b >= 0; b--) {
        ll c = 0;  // 这一位能是 1 的，一共有几个
        for (int i = 1; i <= n; i++) c += cnt[tr[at[i]][(a[i] >> b & 1) ^ 1]];
        bool one = k <= c;
        if (one) kth |= 1 << b;
        else k -= c;  // 不够 k 个，这 c 个都要，下面把它们加起来
        for (int i = 1; i <= n; i++) {
            int o = tr[at[i]][(a[i] >> b & 1) ^ 1];
            if (one) at[i] = o;
            else {
                at[i] = tr[at[i]][a[i] >> b & 1];
                if (o == 0) continue;
                int l = from[o], r = from[o] + cnt[o] - 1;
                for (int p = 0; p < B; p++) {  // 一位一位地看，有几个数和 a[i] 不一样
                    ll x = bit[r][p] - bit[l - 1][p];
                    if (a[i] >> p & 1) x = cnt[o] - x;
                    sum += x << p;
                }
            }
        }
    }
    sum += k * kth;  // 还剩几个，都和第 k 大的一样大
    cout << sum / 2 % 1000000007 << "\n";
    return 0;
}
